#include "CD3D9EffectDetailExtractor.h"
#include "SD3D9Effect.h"
#include "CD3D9EffectCore.h"
#include "CD3D9EffectReader.h"
#include "CD3D9Texture.h"
#include "SD3D9GlobalTweakables.h"
#include "D3D9EffectPassType.h"
#include "IVideoDriver.h"
#include "os.h"
#include "SLight.h"
#include "CD3D9EffectAnnotationHelper.h"
#include "CD3D9Driver.h"
#include "IFileSystem.h"
#include "CD3D9EffectInclude.h"

/*
* TODO: split the extractEffectDetails in parts for a better update service
*/
namespace irr
{
	namespace video
	{
		//< sizeof(effectGlobalParamTypes) / sizeof(char*)
		const char* const effectGlobalParamTypes[] =
		{
			"type_begin",

			//light related
			"Position",
			"Direction",
			"Diffuse",
			"Color", // alias for Diffuse
			"Specular",
			"Ambient",
			"Power",
			"SpecularPower",
			"ConstantAttenuation",
			"LinearAttenuation",
			"QuadraticAttenuation",
			"FallOffAngle",
			"FallOffExponent",
			"Emission",
			"Emissive",
			"Opacity",
			"Refraction",

			//texture related
			"RenderDepthStencilTarget",
			"RenderColorTarget",
			"ViewPortPixelSize",
			"DiffuseMap",
			"SpecularMap",
			"Normal",
			"Environment",
			"EnvMap",
			"EnvironmentNormal",

			//transform/location related
			"World",
			"View",
			"Projection",
			"WorldView",
			"ViewProjection",
			"WorldViewProjection",
			"WorldInverse",
			"ViewInverse",
			"ProjectionInverse",
			"WorldViewInverse",
			"ViewProjectionInverse",
			"WorldViewProjectionInverse",
			"WorldTranspose",
			"ViewTranspose",
			"ProjectionTranspose",
			"WorldViewTranspose",
			"ViewProjectionTranspose",
			"WorldViewProjectionTranspose",
			"WorldInverseTranspose",
			"ViewInverseTranspose",
			"ProjectionInverseTranspose",
			"WorldViewInverseTranspose",
			"ViewProjectionInverseTranspose",
			"WorldViewProjectionInverseTranspose",
			"Transform",
			"LightPosition",
			"CameraPosition",

			//others
			"StandardsGlobal",
			"Height",
			"UnitScale",

			/**
			 * Following Nvidia FXComposer specific...
			 */

			 //resetting view
			 "FXCOMPOSER_RESETPULSE",

			 //mouse inter action
			 "MOUSEPOSITION",
			 "LEFTMOUSEDOWN",
			 "RIGHTMOUSEDOWN",

			 //timing
			 "Time",
		 "ElapsedTime"
	};

	bool CD3D9EffectDetailExtractor::extractEffectDetails(SD3D9Effect& effect)
	{
		if (!effect.isDXEffectValid())
			return false;

		ID3DXEffect* dxEffect = effect.m_Effect;

		D3DXEFFECT_DESC pDesc;
		if (!CD3D9EffectReader::readEffectDescription(dxEffect, pDesc)) {
			os::Printer::log("Could not read dxEffect description. The automatic value setting is disabled!", ELL_ERROR);
			return false;
		}
		char effectDescription[1024];
		sprintf(effectDescription, "\nName: \"%s\"\nCreator: \"%s\"\nFunctions: %d\nParameres: %d\nTechniques: %d\n\n",
			effect.m_fileName.c_str(), pDesc.Creator, pDesc.Functions, pDesc.Parameters, pDesc.Techniques);
		os::Printer::log("Effect Info", &effectDescription[0], ELL_INFORMATION);

		extractGlobalEffectMetadata(effect, dxEffect);

		for (u32 idT = 0; idT < pDesc.Techniques; ++idT)
		{
			//get the handle of technique addressed by an indexed through "idT"		
			D3DXHANDLE hndT = dxEffect->GetTechnique(idT);
			if (!hndT)
				continue;

			//read the technique desc
			D3DXTECHNIQUE_DESC tDesc;
			if (!CD3D9EffectReader::readTechniqueDescription(dxEffect, hndT, tDesc))
			{
				os::Printer::log("Could not read technique description.", ELL_ERROR);
			}
			else
			{
				//get the name
				core::stringc tname = tDesc.Name;
				addTechnique(effect, tname, hndT);
				processPassesForTechnique(effect, dxEffect, hndT, tname, tDesc);
			}

		}

		for (s32 pidx = 1; pidx < EGTT_END; ++pidx)
		{
			determineGlobalTweakablesBySemanticID(pidx, effect);
		}

		for (u32 idP = 0; idP < pDesc.Parameters; ++idP)
		{
			//get the handle of parameter addressed by an indexed through "idP"
			D3DXHANDLE paramHandle = dxEffect->GetParameter(NULL, idP);

			D3DXPARAMETER_DESC pDesc1;
			if (CD3D9EffectReader::readParameterDescription(dxEffect, paramHandle, pDesc1) && pDesc1.Name)
			{
				for (u32 idx = 0; idx < effect.m_technique.size(); ++idx)
				{
					updateScriptLoopClearValues(dxEffect, paramHandle, pDesc1.Name, effect.m_technique[idx].m_techniqueDesc.m_scrLoop);

					for (u32 idy = 0; idy < effect.m_technique[idx].m_pass.size(); ++idy)
					{
						updateScriptLoopClearValues(dxEffect, paramHandle, pDesc1.Name, effect.m_technique[idx].m_pass[idy].m_desc.m_scrLoop);
					}
				}
			}
		}
		return true;
	}

	void CD3D9EffectDetailExtractor::updateScriptLoopClearValues(ID3DXEffect* dxEffect, D3DXHANDLE paramHandle, const char* paramName, core::array<SD3D9EffectScriptLoop>& scriptLoops)
	{
		for (u32 i = 0; i < scriptLoops.size(); ++i)
		{
			if (scriptLoops[i].m_clearColorID.equals_ignore_case(paramName))
			{
				dxEffect->GetFloatArray(paramHandle, scriptLoops[i].m_clearColor, sizeof(float) * 4);
			}
			if (scriptLoops[i].m_clearDepthID.equals_ignore_case(paramName))
			{
				dxEffect->GetFloat(paramHandle, &scriptLoops[i].m_clearDepth);
			}
		}
	}

	void CD3D9EffectDetailExtractor::extractGlobalEffectMetadata(SD3D9Effect& effect, ID3DXEffect* dxEffect)
	{
		D3DXHANDLE paramHandle = NULL;
		if ((paramHandle = CD3D9EffectReader::getParameterBySemantic(dxEffect, "STANDARDSGLOBAL"))
			|| (paramHandle = dxEffect->GetParameterByName(NULL, "Script")))
		{
			core::stringc script = "";
			core::stringc scriptOrder = "";
			core::stringc scriptClass = "";
			core::stringc scriptOutupt = "";

			if (!CD3D9EffectReader::findAnnotationString(dxEffect, paramHandle, "ScriptOrder", scriptOrder))
			{
				os::Printer::log("Annotation 'ScriptOrder' not found for given Effect.", effect.m_fileName.c_str(), ELL_WARNING);
			}
			if (!CD3D9EffectReader::findAnnotationString(dxEffect, paramHandle, "ScriptClass", scriptClass))
			{
				os::Printer::log("Annotation 'ScriptClass' not found for given Effect.", effect.m_fileName.c_str(), ELL_WARNING);
			}
			if (!CD3D9EffectReader::findAnnotationString(dxEffect, paramHandle, "ScriptOutput", scriptOutupt))
			{
				os::Printer::log("Annotation 'ScriptOutput' not found for given Effect.", effect.m_fileName.c_str(), ELL_WARNING);
			}
			if (!CD3D9EffectReader::findAnnotationString(dxEffect, paramHandle, "Script", script))
				os::Printer::log("Annotation 'Script' not found for given Effect.", effect.m_fileName.c_str(), ELL_WARNING);

			effect.setEffectDescription(scriptClass, scriptOrder, scriptOutupt, script);
		}
	}

	void CD3D9EffectDetailExtractor::processPassesForTechnique(SD3D9Effect& effect, ID3DXEffect* dxEffect, D3DXHANDLE hndT, const core::stringc& techniqueName, const D3DXTECHNIQUE_DESC& techniqueDesc)
		{
			core::stringc tmpScript;
			s32 notAddedPassCnt = 0;

			for (u32 idPass = 0; idPass < techniqueDesc.Passes; ++idPass)
			{
				D3DXHANDLE hndP = dxEffect->GetPass(hndT, idPass);

				if (!hndP)
					continue;

				D3DXPASS_DESC passDesc;
				if (!CD3D9EffectReader::readPassDescription(dxEffect, hndP, passDesc) || !passDesc.Name)
				{
					os::Printer::log("Could not read pass description. ", techniqueName.c_str(), ELL_ERROR);
					notAddedPassCnt++;
				}
				else
				{
					addPassToTechnique(effect, techniqueName, passDesc.Name, idPass, hndP);

					if (!effect.hasTechniqueValidScript(techniqueName))
					{
						tmpScript += "pass=";
						tmpScript += passDesc.Name;
						tmpScript += ";";
					}
				}
			}

			if (notAddedPassCnt == techniqueDesc.Passes)
			{
				for (u32 idPass = 0; idPass < techniqueDesc.Passes; ++idPass)
				{
					char tmp[128];
					sprintf_s(tmp, 128, "xtraadd_%ud", idPass);
					addPassToTechnique(effect, techniqueName, core::stringc(tmp), idPass, NULL);

					if (!effect.hasTechniqueValidScript(techniqueName))
					{
						tmpScript += "pass=";
						tmpScript += core::stringc(tmp);
						tmpScript += ";";
					}
				}
			}

			if (!effect.hasTechniqueValidScript(techniqueName) && tmpScript.size() > 0)
			{
				SD3D9EffectTechnique* tech = effect.getTechnique(techniqueName);
				if (tech)
					tech->m_techniqueDesc.checkScript(tmpScript);
			}
		}

		const core::stringc CD3D9EffectDetailExtractor::createTexture(SD3D9Effect& effect, D3DXHANDLE pHandle)
		{
			STextureObjectInformation toi = CD3D9EffectReader::getTextureObjectInformation(effect.m_Effect, pHandle);
			if (toi.m_type == STT_DUMMY)
				return "";

			switch (toi.m_type)
			{
			case STT_FUNCTION_TEXTURE:
			{
				if (!createFunctionTexture(effect, pHandle, toi.m_name))
				{
					os::Printer::log("Could not create function texture.", toi.m_name.c_str(), ELL_ERROR);
					return "";
				}
				else
				{
					os::Printer::log("Create function texture successfully.", toi.m_name.c_str(), ELL_INFORMATION);
				}
			}
			break;
			case STT_RENDER_COLOR_TARGET:
			{
				if (!createTargetTexture(effect, pHandle, toi.m_name))
				{
					os::Printer::log("Could not create target texture.", toi.m_name.c_str(), ELL_ERROR);
					return "";
				}
				else
				{
					os::Printer::log("create target texture successfully.", toi.m_name.c_str(), ELL_INFORMATION);
				}
			}
			break;
			case STT_DEPTH_STENCIL_TARGET:
			{
				os::Printer::log("depth texture found. There was automaticly created with the target texture.", toi.m_name.c_str(), ELL_INFORMATION);
			}
			break;
			case STT_STANDARD_TEXTURE:
			default:
			{
				if (!createStandardTexture(effect, pHandle, toi.m_name))
				{
					os::Printer::log("Could not create standard texture.", toi.m_name.c_str(), ELL_ERROR);
					return "";
				}
				else
				{
					os::Printer::log("Create standard texture successfully.", toi.m_name.c_str(), ELL_INFORMATION);
				}
			}
			};
			return toi.m_name;
		}

		bool CD3D9EffectDetailExtractor::createStandardTexture(SD3D9Effect& effect, D3DXHANDLE pHandle, const core::stringc& _name)
		{
			ID3DXEffect* dxEffect = effect.m_Effect;
			IDirect3DBaseTexture9* baseTexture = NULL;
			if (dxEffect == NULL || pHandle == NULL)
				return false;

			if (!CD3D9EffectReader::isParameterAnnotation(dxEffect, pHandle))
				return false;

			core::stringc texturetype;
			core::stringc textureResource;
			D3DRESOURCETYPE texType;


			if (!CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "ResourceName", textureResource) && textureResource.size() <= 0)
			{
				os::Printer::log("Could not determine the resourcename!", _name.c_str(), ELL_ERROR);
				return false;
			}

			if (!CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "ResourceType", texturetype))
			{
				os::Printer::log("Could not determine the resourcetype! Set to default 2d.", _name.c_str(), ELL_ERROR);
				texturetype = "2d";
			}

			if (_strcmpi(texturetype.c_str(), "3d") == 0)
			{
				texType = D3DRTYPE_VOLUMETEXTURE;
			}
			else if (_strcmpi(texturetype.c_str(), "cube") == 0)
			{
				texType = D3DRTYPE_CUBETEXTURE;
			}
			else
			{
				texType = D3DRTYPE_TEXTURE;
			}
			bool defaultFormat = false;

			IDirect3DDevice9* dev = NULL;
			dxEffect->GetDevice(&dev);
			if (!textureResource.empty())
			{
				//now load all textures, if could be found
				IDirect3DCubeTexture9* cubeTexture = NULL;
				IDirect3DTexture9* texture = NULL;
				IDirect3DVolumeTexture9* volumeTexture = NULL;

				switch (texType)
				{
				case D3DRTYPE_VOLUMETEXTURE:
					if (FAILED(CD3D9EffectCore::stubD3DXCreateVolumeTextureFromFile(dev, textureResource.c_str(), &volumeTexture)))
					{
						os::Printer::log("could not create volume texture from file!", textureResource.c_str(), ELL_ERROR);
						return false;
					}
					baseTexture = volumeTexture;
					break;
				case D3DRTYPE_CUBETEXTURE:
					if (FAILED(CD3D9EffectCore::stubD3DXCreateCubeTextureFromFile(dev, textureResource.c_str(), &cubeTexture)))
					{
						os::Printer::log("could not create cube texture from file!", textureResource.c_str(), ELL_ERROR);
						return false;
					}
					baseTexture = cubeTexture;
					break;
				case D3DRTYPE_TEXTURE:
					if (FAILED(CD3D9EffectCore::stubD3DXCreateTextureFromFile(dev, textureResource.c_str(), &texture)))
					{
						os::Printer::log("could not create texture from file!", textureResource.c_str(), ELL_ERROR);
						return false;
					}
					baseTexture = texture;
					break;
				default:
					os::Printer::log("Unknown texture type in function shading", ELL_ERROR);
				};
			}

			if (baseTexture)
			{
				effect.addTexture(_name, baseTexture);
				if (FAILED(dxEffect->SetTexture(pHandle, baseTexture)))
				{
					os::Printer::log("could not set the dxEffect texture!", ELL_ERROR);
				}
			}
			return true;
		}

		core::dimension2d<u32> CD3D9EffectDetailExtractor::getTextureSizeFromAnnotation(SD3D9Effect& effect, D3DXHANDLE pHandle, const core::stringc& _name)
		{
			ID3DXEffect* dxEffect = effect.m_Effect;
			if (dxEffect == NULL || pHandle == NULL)
				return core::dimension2d<u32>();
			if (!CD3D9EffectReader::isParameterAnnotation(dxEffect, pHandle))
				return core::dimension2d<u32>();

			core::dimension2d<u32> result;
			float2 viewPortRatio = { -1.0f, -1.0f };
			float2 dimensions = { -1.0f, -1.0f };


			if (!CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "Dimensions", dimensions))
			{
				os::Printer::log("(createTargetTexture) No dimensions found", _name.c_str(), ELL_WARNING);
				int width = -1;
				int height = -1;
				if (!CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "Width", &width))
				{
					width = 64;
				}
				if (!CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "Height", &height))
				{
					height = 64;
				}
				dimensions[0] = (float)width;
				dimensions[1] = (float)height;
			}
			if (CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "ViewPortRatio", viewPortRatio))
			{
				core::rect<s32> r = effect.m_Driver->getViewPort();
				result = core::dimension2di((u32)(r.getWidth() * viewPortRatio[0]), (u32)(r.getHeight() * viewPortRatio[1]));
				result.Height <<= 1;
				result.Width <<= 1;
			} 
			else
			{
				os::Printer::log("(createTargetTexture) No viewportratio found", _name.c_str(), ELL_WARNING);
				result = core::dimension2di((u32)(dimensions[0]), (u32)(dimensions[1]));
			}

			return result;
		}


		bool CD3D9EffectDetailExtractor::createTargetTexture(SD3D9Effect& effect, D3DXHANDLE pHandle, const core::stringc& _name)
		{
			ID3DXEffect* dxEffect = effect.m_Effect;
			if (dxEffect == NULL || pHandle == NULL)
				return false;
			if (!CD3D9EffectReader::isParameterAnnotation(dxEffect, pHandle))
				return false;

			int mipmaplevel = 1;
			float2 viewPortRatio = { -1.0f, -1.0f };
			float2 dimensions = { -1.0f, -1.0f };

			DWORD usage = 0;

			if (!CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "MipLevels", mipmaplevel))
			{
				os::Printer::log("(createTargetTexture) No miplevels found", _name.c_str(), ELL_WARNING);
			}
			ITexture* tex = 0;
			const core::dimension2d<u32> texDim = getTextureSizeFromAnnotation(effect, pHandle, _name);
			if (texDim.Width == 0 || texDim.Height == 0)
			{
				os::Printer::log("Could not determine texture size!", _name.c_str(), ELL_ERROR);
				return false;
			}
			switch (getTextureTypeFromAnnotation(effect, pHandle))
			{
				case D3DRTYPE_VOLUMETEXTURE:
					os::Printer::log("Volume texture as render target is not supported!", _name.c_str(), ELL_ERROR);
					return false;
				case D3DRTYPE_CUBETEXTURE:
					tex = ((CD3D9Driver*)effect.m_Driver)->addRenderTargetCubeTexture(texDim, _name.c_str(), ECF_R32F);
					tex->grab();
					break;
				case D3DRTYPE_TEXTURE:
					tex = ((CD3D9Driver*)effect.m_Driver)->createRenderTargetTexture(texDim, _name.c_str());
					//tex = effect.m_Driver->addRenderTargetTexture(texDim, _name.c_str(), ECF_UNKNOWN);
					//tex->grab();
					break;
			}
			if (tex != 0)
			{
				effect.addTexture(_name, tex);
				return true;
			}
			return false;
		}

		D3DRESOURCETYPE CD3D9EffectDetailExtractor::getTextureTypeFromAnnotation(SD3D9Effect& effect, D3DXHANDLE pHandle)
		{
			ID3DXEffect* dxEffect = effect.m_Effect;
			if (dxEffect == NULL || pHandle == NULL)
				return D3DRTYPE_TEXTURE;
			if (!CD3D9EffectReader::isParameterAnnotation(dxEffect, pHandle))
				return D3DRTYPE_TEXTURE;
			core::stringc texturetype = "";

			if (!CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "ResourceType", texturetype))
			{
				if (!CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "TextureType", texturetype))
				{
					os::Printer::log("Could not determine the resourcetype! Set to default 2d.", ELL_ERROR);
					texturetype = "2d";
				}
			}
			if (_strcmpi(texturetype.c_str(), "3d") == 0)
			{
				return D3DRTYPE_VOLUMETEXTURE;
			}
			else if (_strcmpi(texturetype.c_str(), "cube") == 0)
			{
				return D3DRTYPE_CUBETEXTURE;
			}
			return D3DRTYPE_TEXTURE;
		}

		bool CD3D9EffectDetailExtractor::createFunctionTexture(SD3D9Effect& effect, D3DXHANDLE pHandle, const core::stringc& _name)
		{
			if (!effect.isDXEffectValid() || pHandle == NULL || !CD3D9EffectReader::isParameterAnnotation(effect.m_Effect, pHandle))
				return false;

			ID3DXEffect* dxEffect = effect.m_Effect;
			IDirect3DBaseTexture9* baseTexture = NULL;
			CD3D9EffectFormatHelper			m_helper;
			D3DFORMAT format = m_helper.getFormatByName("a8r8g8b8");
			core::stringc function;
			core::stringc texturetype;
			float3 dimensions = { -1.0f,-1.0f,-1.0 };
			float2 viewPortRatio = { -1.0f,-1.0f };
			float2 viewPortDim = { -1.0f,-1.0f };
			s32 width = -1;
			s32 height = -1;
			f32 depth = 64;
			s32 level = 1;
			DWORD usage = 0;
			core::stringc fmt;

			if (!CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "Function", function) && function.size() <= 0)
			{
				os::Printer::log("Could not found any shader functions!", ELL_ERROR);
				return false;
			}

			if (CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "Format", fmt))
			{
				format = m_helper.getFormatByName(fmt);
				if (format == D3DFMT_UNKNOWN)
					format = m_helper.getFormatByName("a8r8g8b8");
			}

			CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "TextureType", texturetype);
			CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "Depth", &depth);

			if (!CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "Dimensions", (float*)dimensions))
			{
				os::Printer::log("(createFunctionTexture) No dimensions found", _name.c_str(), ELL_WARNING);
				if (!CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "Width", &width))
				{
					os::Printer::log("(createFunctionTexture) No width found", _name.c_str(), ELL_WARNING);
					width = 64;
				}
				if (!CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "Height", &height))
				{
					os::Printer::log("(createFunctionTexture) No height found", _name.c_str(), ELL_WARNING);
					height = 64;
				}
			}
			else
			{
				if (dimensions[2] != -1)
					depth = dimensions[2];
				width = (int)dimensions[0];
				height = (int)dimensions[1];
			}
			if (!CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "ViewPortDimensions", viewPortDim))
			{
				os::Printer::log("(createFunctionTexture) No viewportdimension found", _name.c_str(), ELL_WARNING);
			}
			else
			{
				core::rect<s32> r = effect.m_Driver->getViewPort();
				width = (int)(r.getWidth() / (int)viewPortDim[0]);
				height = (int)(r.getHeight() / (int)viewPortDim[2]);
			}

			//following maybe not right
			if (!CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "Level", &level))
			{
				CD3D9EffectReader::findAnnotationValue(dxEffect, pHandle, "MipLevels", &level);
			}

			D3DRESOURCETYPE texType = getTextureTypeFromAnnotation(effect, pHandle);

			bool defaultFormat = false;
			IDirect3D9* d3d9 = effect.m_Driver->getExposedVideoData().D3D9.D3D9;
			IDirect3DDevice9* dev = NULL;
			dxEffect->GetDevice(&dev);

			if (d3d9)
			{
				//okay we achieved that all devices the same..
				//todo: do it for all devices
				IDirect3DSurface9* backBuf = NULL;
				if (!FAILED(dev->GetBackBuffer(0, 0, D3DBACKBUFFER_TYPE_MONO, &backBuf)))
				{
					D3DSURFACE_DESC pDesc;
					if (!FAILED(backBuf->GetDesc(&pDesc)))
					{
						if (FAILED(d3d9->CheckDeviceFormat(0, D3DDEVTYPE_HAL, pDesc.Format, usage, texType, format)))
						{
							//os::Printer::log("Could not use the given format. Set to default format a8r8g8b8!", ELL_ERROR);
							defaultFormat = true;
						}
					}
				}
				if (backBuf)
					backBuf->Release();
			}
			if (defaultFormat)
				format = m_helper.getFormatByName("a8r8g8b8");

			//create an dxEffect compiler to compile the specified function
			ID3DXEffectCompiler* effectCompiler = NULL;
			ID3DXBuffer* errBuffer = NULL;
			CD3D9EffectInclude include(effect.m_fileSystem);
			
			if (FAILED(CD3D9EffectCore::stubD3DXCreateEffectCompilerFromFile(effect.m_fileSystem->getAbsolutePath(effect.m_fileName.c_str()).c_str()
				, NULL
				, &include
				, 0
				, &effectCompiler
				, &errBuffer)))
			{
				os::Printer::log("error create dxEffect compiler from file ", ELL_INFORMATION);
				if (errBuffer)
				{
					os::Printer::log((c8*)errBuffer->GetBufferPointer());
					errBuffer->Release();
				}
				return false;
			}

			D3DXHANDLE funcHandle = effectCompiler->GetFunctionByName(function.c_str());
			if (funcHandle == NULL)
			{
				os::Printer::log("could not found the function ", (c8*)function.c_str(), ELL_ERROR);
				if (effectCompiler)
					effectCompiler->Release();

				return false;
			}
			ID3DXBuffer* pShader = NULL;
			ID3DXConstantTable* pConstantTable = NULL;
			DWORD Flags = 0;
#ifdef SHADER_BACKWARDS_COMPATIBILITY
			Flags |= D3DXSHADER_ENABLE_BACKWARDS_COMPATIBILITY;
#endif

			if (FAILED(effectCompiler->CompileShader(funcHandle, "tx_1_0", Flags, &pShader, &errBuffer, &pConstantTable)))
			{
				if (errBuffer)
				{
					os::Printer::log((c8*)errBuffer->GetBufferPointer());
					errBuffer->Release();
				}

				if (effectCompiler)
					effectCompiler->Release();

				return false;
			}

			//now we generate form the shader a texture shader
			ID3DXTextureShader* textureShader = NULL;
			if (FAILED(CD3D9EffectCore::stubD3DXCreateTextureShader((DWORD*)pShader->GetBufferPointer(), &textureShader)))
			{
				if (pShader)
					pShader->Release();
				if (pConstantTable)
					pConstantTable->Release();
				if (effectCompiler)
					effectCompiler->Release();
				os::Printer::log("could not create texture shader!", ELL_ERROR);
				return false;
			}

			//the last step is to associate the texture shader to a new created texture
			IDirect3DCubeTexture9* cubeTexture = NULL;
			IDirect3DTexture9* texture = NULL;
			IDirect3DVolumeTexture9* volumeTexture = NULL;

			switch (texType)
			{
			case D3DRTYPE_VOLUMETEXTURE:
				if (FAILED(dev->CreateVolumeTexture(width, height, (UINT)depth, level, 0, format, D3DPOOL_MANAGED, &volumeTexture, NULL)))
				{
					if (pShader)
						pShader->Release();
					if (pConstantTable)
						pConstantTable->Release();
					if (effectCompiler)
						effectCompiler->Release();
					if (textureShader)
						textureShader->Release();
					os::Printer::log("could not create texture shader!", ELL_ERROR);
					return false;
				}
				if (FAILED(CD3D9EffectCore::stubD3DXFillVolumeTextureTX(volumeTexture, textureShader)))
				{
					if (pShader)
						pShader->Release();
					if (pConstantTable)
						pConstantTable->Release();
					if (effectCompiler)
						effectCompiler->Release();
					if (textureShader)
						textureShader->Release();
					if (volumeTexture)
						volumeTexture->Release();
					os::Printer::log("could not associate texture with a shader!", ELL_ERROR);
					return false;
				}
				baseTexture = volumeTexture;
				break;
			case D3DRTYPE_CUBETEXTURE:
				if (FAILED(dev->CreateCubeTexture(width, level, 0, format, D3DPOOL_MANAGED, &cubeTexture, NULL)))
				{
					if (pShader)
						pShader->Release();
					if (pConstantTable)
						pConstantTable->Release();
					if (effectCompiler)
						effectCompiler->Release();
					if (textureShader)
						textureShader->Release();
					os::Printer::log("could not create cube texture shader!", ELL_ERROR);
					return false;
				}
				if (FAILED(CD3D9EffectCore::stubD3DXFillCubeTextureTX(cubeTexture, textureShader)))
				{
					if (pShader)
						pShader->Release();
					if (pConstantTable)
						pConstantTable->Release();
					if (effectCompiler)
						effectCompiler->Release();
					if (textureShader)
						textureShader->Release();
					if (cubeTexture)
						cubeTexture->Release();
					os::Printer::log("could not associate texture with a shader!", ELL_ERROR);
					return false;
				}
				baseTexture = cubeTexture;
				break;
			case D3DRTYPE_TEXTURE:
				if (FAILED(dev->CreateTexture(width, height, level, 0, format, D3DPOOL_MANAGED, &texture, NULL)))
				{
					if (pShader)
						pShader->Release();
					if (pConstantTable)
						pConstantTable->Release();
					if (effectCompiler)
						effectCompiler->Release();
					if (textureShader)
						textureShader->Release();
					os::Printer::log("could not create texture shader!", ELL_ERROR);
					return false;
				}
				if (FAILED(CD3D9EffectCore::stubD3DXFillTextureTX(texture, textureShader)))
				{
					if (pShader)
						pShader->Release();
					if (pConstantTable)
						pConstantTable->Release();
					if (effectCompiler)
						effectCompiler->Release();
					if (textureShader)
						textureShader->Release();
					if (texture)
						texture->Release();
					os::Printer::log("could not associate texture with a shader!", ELL_ERROR);
					return false;
				}
				baseTexture = texture;
				break;
			default:
				os::Printer::log("Unknown texture type in function shading", ELL_ERROR);
			};

			if (textureShader)
				textureShader->Release();
			if (pConstantTable)
				pConstantTable->Release();
			if (effectCompiler)
				effectCompiler->Release();
			if (pShader)
				pShader->Release();


			if (baseTexture)
			{
				effect.addTexture(_name, baseTexture);
				if (FAILED(dxEffect->SetTexture(pHandle, baseTexture)))
				{
					os::Printer::log("Could not set the created dxEffect texture!", ELL_ERROR);
				}
			}
			return true;
		}

		void CD3D9EffectDetailExtractor::addTechnique(SD3D9Effect& effect, const core::stringc& _techniqueName, D3DXHANDLE pHandle)
		{
			core::stringc scriptOrder = "";
			core::stringc scriptClass = "";
			core::stringc scriptOutupt = "";
			core::stringc script = "";

			if (effect.isDXEffectValid()) {
				ID3DXEffect* dxEffect = effect.m_Effect;

				if (!CD3D9EffectReader::isTechniqueAnnotation(dxEffect, pHandle))
				{
					os::Printer::log("Annotation not found for given dxEffect technique.", _techniqueName.c_str(), ELL_WARNING);
				}
				else
				{
					/*
						The lines except for script are necessary
					*/
					if (!CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "ScriptOrder", scriptOrder))
					{
						os::Printer::log("Annotation 'ScriptOrder' not found for given dxEffect technique.", _techniqueName.c_str(), ELL_WARNING);
					}
					if (!CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "ScriptClass", scriptClass))
					{
						os::Printer::log("Annotation 'ScriptClass' not found for given dxEffect technique.", _techniqueName.c_str(), ELL_WARNING);
					}
					if (!CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "ScriptOutput", scriptOutupt))
					{
						os::Printer::log("Annotation 'ScriptOutput' not found for given dxEffect technique.", _techniqueName.c_str(), ELL_WARNING);
					}
					if (!CD3D9EffectReader::findAnnotationString(dxEffect, pHandle, "Script", script))
					{
						os::Printer::log("Annotation 'Script' not found for given dxEffect technique.", _techniqueName.c_str(), ELL_WARNING);
					}
				}
			}
			effect.addTechnique(_techniqueName, scriptClass, scriptOrder, scriptOutupt, script);
		}

		void CD3D9EffectDetailExtractor::addPassToTechnique(SD3D9Effect& effect, const core::stringc& _techniqueName, const core::stringc& _passName, u32 idPass, D3DXHANDLE pHandle)
		{
			if (!effect.isDXEffectValid() || !effect.hasTechnique(_techniqueName))
				return;

			SD3D9EffectTechnique* tech = effect.getTechnique(_techniqueName);
			if (!tech)
				return;
			const EffectPassType met = effect.getEffectPassType();
			core::stringc scriptVal = "";
			bool isScene = false;

			if (pHandle &&
				CD3D9EffectReader::isPassAnnotation(effect.m_Effect, pHandle) &&
				CD3D9EffectReader::findAnnotationString(effect.m_Effect, pHandle, "Script", scriptVal))
			{
				if ((met > EPT_OBJECT && met < EPT_PRESCENEOROBJECT) || met >= EPT_PRESCENEOROBJECT && effect.m_isSceneEffect)
					isScene = true;
			}
			else
			{
				scriptVal = "Draw=Geometry;";
				os::Printer::log("Annotation 'Script' not found for given dxEffect pass, but \"Draw=Geometry;\" was added to the pass and we expect that this shader is an object shader.", _passName.c_str(), ELL_WARNING);
			}
			tech->addPass(_passName, idPass, scriptVal, isScene);
		}

		void CD3D9EffectDetailExtractor::determineGlobalTweakablesBySemanticID(s32 _typeId, SD3D9Effect& effect)
		{
			core::stringc semanticName = effectGlobalParamTypes[_typeId];
			ID3DXEffect* dxEffect = effect.m_Effect;

			D3DXEFFECT_DESC effectDesc;
			if (!CD3D9EffectReader::readEffectDescription(dxEffect, effectDesc) || effectDesc.Parameters <= 0)
				return;

			for (u32 idx = 0; idx < effectDesc.Parameters; ++idx)
			{
				D3DXPARAMETER_DESC paramDesc;
				D3DXHANDLE paramHandle;
				if (!readParameterDescription(dxEffect, idx, paramHandle, paramDesc))
					continue;

				if (core::stringc(paramDesc.Semantic).equals_ignore_case(semanticName))
				{
					processGlobalTweakable(paramHandle, paramDesc, _typeId, effect);
				}
			}
		}

	bool CD3D9EffectDetailExtractor::readParameterDescription(ID3DXEffect* dxEffect, u32 index, D3DXHANDLE& handle, D3DXPARAMETER_DESC& paramDesc)
	{
		return CD3D9EffectReader::readIndexedParameterDescription(dxEffect, index, handle, paramDesc) &&
			paramDesc.Semantic && paramDesc.Name;
	}

	void CD3D9EffectDetailExtractor::processGlobalTweakable(D3DXHANDLE handle, const D3DXPARAMETER_DESC& paramDesc, s32 typeId, SD3D9Effect& effect)
		{
			printf("FOUND: Global Tweakable: %s \n", paramDesc.Semantic);

			core::array<SD3D9EffectGlobalTweakableAnnotation> annotations = CD3D9EffectReader::getAnnotations(effect.m_Effect, handle, paramDesc.Annotations);

			core::stringc objVal;
			core::stringc spVal;
			const E_EGTweakTypeGroup tweakTypeGroup = CD3D9EffectAnnotationHelper::getGlobalTweakableTypeGroup((E_GlobalTweakableSemanticTypes)typeId, annotations, objVal);

			if (tweakTypeGroup == EEGTT_CAMERA || tweakTypeGroup == EEGTT_LIGHT || tweakTypeGroup == EEGTT_MATERIAL)
			{
				spVal = getAnnotationValue(annotations, "space");
			}

			createAndAddTweakable(tweakTypeGroup, typeId, core::stringc(paramDesc.Name), objVal, spVal, handle, effect);
		}

		core::stringc CD3D9EffectDetailExtractor::getAnnotationValue(const core::array<SD3D9EffectGlobalTweakableAnnotation>& annotations, const core::stringc& name)
		{
			for (u32 i = 0; i < annotations.size(); ++i)
			{
				if (annotations[i].isName(name))
				{
					return annotations[i].m_value;
				}
			}
			return "";
		}

		void CD3D9EffectDetailExtractor::createAndAddTweakable(E_EGTweakTypeGroup tweakTypeGroup, s32 typeId, const core::stringc& tweakableName, const core::stringc& objVal, const core::stringc& spVal, D3DXHANDLE handle, SD3D9Effect& effect)
		{
			switch (tweakTypeGroup)
			{
			case EEGTT_TRANSFORM:
				effect.addGlobalTweakable(new SD3D9TransformGlobalTweakable(tweakableName, (E_GlobalTweakableSemanticTypes)typeId, objVal));
				break;
			case EEGTT_CAMERA:
				effect.addGlobalTweakable(new SD3D9CameraGlobalTweakable(tweakableName, (E_GlobalTweakableSemanticTypes)typeId, objVal, spVal));
				break;
			case EEGTT_MATERIAL:
				effect.addGlobalTweakable(new SD3D9MaterialGlobalTweakable(tweakableName, (E_GlobalTweakableSemanticTypes)typeId, objVal, spVal));
				break;
			case EEGTT_LIGHT:
				effect.addGlobalTweakable(new SD3D9LightGlobalTweakable(tweakableName, (E_GlobalTweakableSemanticTypes)typeId, objVal, spVal));
				break;
			case EEGTT_TEXTURE:
			{
				const core::stringc textureName = createTexture(effect, handle);
				if (!textureName.empty())
				{
					effect.addGlobalTweakable(new SD3D9TextureGlobalTweakable(tweakableName, (E_GlobalTweakableSemanticTypes)typeId, objVal, textureName));
				}
				break;
			}
			case EEGTT_OTHER:
				effect.addGlobalTweakable(new SD3D9OtherGlobalTweakable(tweakableName, (E_GlobalTweakableSemanticTypes)typeId, objVal));
				break;
			case EEGTT_RESET:
				effect.addGlobalTweakable(new SD3D9ResetGlobalTweakable(tweakableName, (E_GlobalTweakableSemanticTypes)typeId, objVal));
				break;
			case EEGTT_MOUSE:
				effect.addGlobalTweakable(new SD3D9MouseGlobalTweakable(tweakableName, (E_GlobalTweakableSemanticTypes)typeId, objVal));
				break;
			case EEGTT_TIMING:
				effect.addGlobalTweakable(new SD3D9TimingGlobalTweakable(tweakableName, (E_GlobalTweakableSemanticTypes)typeId, objVal));
				break;
			default:
				break;
			}
		}

	} // end namespace video
} // end namespace irr
