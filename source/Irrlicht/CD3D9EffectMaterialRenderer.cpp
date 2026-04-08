// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

/**
 * TODO: split the extractEffectDetails in parts for a better update service
 */

#include "IrrCompileConfig.h"
#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "CD3D9EffectCore.h"
#include "CD3D9EffectMaterialRenderer.h"
#include "D3D9EffectTypes.h"
#include "SD3D9EffectGlobalTweakableAnnotation.h"
#include "CD3D9EffectAnnotationHelper.h"
#include "CD3D9EffectReader.h"
#include "IEffectSetCallBack.h"
#include "IVideoDriver.h"
#include "os.h"
#include "irrString.h"
#include "CD3D9Texture.h"
#include "IRenderPipeline.h"
#include "IrrlichtDevice.h"
//#include "ICameraSceneNode.h"
#include "ILightSceneNode.h"
#include "IFileSystem.h"
#include "CD3D9Driver.h"
#include "CD3D9EffectInclude.h"
#include "CD3D9EffectMatrixHelper.h"

#ifndef _IRR_D3D_NO_SHADER_DEBUGGING
#include <stdio.h>
#endif

namespace irr
{
namespace video  
{

//! Public constructor
CD3D9EffectMaterialRenderer::CD3D9EffectMaterialRenderer(core::array<IDirect3DDevice9*> d3ddev, 
														 video::IVideoDriver *driver,
														 irr::io::IFileSystem* io,
														 s32& outMaterialTypeNr, const c8* effectProgram, bool preShader,
														 bool asObjectEffect,
														 IEffectSetCallBack* callback, s32 userData)
	: Driver(driver)
	, CallBack(callback)
	, UserData(userData)
	, IO(io)
	, m_isObject(asObjectEffect)
	, m_effectProgram(effectProgram)
	, m_isNewRenderTarget(false)
	, m_currentPass(-1)
	, m_outputTexture(NULL) // Initialize output texture for effect chaining
{
	SceneGeometryPass = false;
	outMaterialTypeNr = -1;
	deviceIndex = 0;

	if (!loadEffectsForAllDevices(d3ddev, preShader))
	{
		cleanup();
		return;
	}
	if (!initializeTechnique(d3ddev.size()))
	{
		cleanup();
		return;
	}
	registerCallbackAndMaterial(outMaterialTypeNr);
}

//! Destructor
CD3D9EffectMaterialRenderer::~CD3D9EffectMaterialRenderer()
{
	for(u32 idy = 0; idy < pEffects.size(); ++idy)
	{
		pEffects[idy].Release();
	}
	pEffects.clear();

	if(CallBack)
		CallBack->drop();
}

DWORD CD3D9EffectMaterialRenderer::buildShaderFlags(bool preShader) const {
	DWORD dwShaderFlags = D3DXFX_NOT_CLONEABLE;
	#ifndef _IRR_D3D_NO_SHADER_DEBUGGING
		dwShaderFlags |= D3DXSHADER_FORCE_VS_SOFTWARE_NOOPT;
	#endif
	#ifndef _IRR_D3D_NO_SHADER_DEBUGGING
		dwShaderFlags |= D3DXSHADER_FORCE_PS_SOFTWARE_NOOPT;
	#endif
	if(!preShader)
		dwShaderFlags |= D3DXSHADER_NO_PRESHADER;
	return dwShaderFlags;
}

bool CD3D9EffectMaterialRenderer::loadEffectsForAllDevices(core::array<IDirect3DDevice9*>& devices, bool preShader)
{
	DWORD dwShaderFlags = buildShaderFlags(preShader);
	CD3D9EffectInclude include(IO);
	for(u32 idx = 0; idx < devices.size(); ++idx)
	{
		if (!loadSingleEffect(devices[idx], idx, dwShaderFlags, include))
			return false;
	}
	return true;
}

bool CD3D9EffectMaterialRenderer::loadSingleEffect(IDirect3DDevice9* device, u32 idx, DWORD flags, CD3D9EffectInclude& include)
{
	LPD3DXBUFFER errors;
	ID3DXEffect* effect = NULL;
	if(FAILED(CD3D9EffectCore::stubD3DXCreateEffectFromFile(device,
		IO->getAbsolutePath(m_effectProgram).c_str(),
		NULL, 
		&include, 
		flags, 
		NULL, 
		&effect,
		&errors)))
	{
		if (errors)
		{
			os::Printer::log((c8*)errors->GetBufferPointer());
			errors->Release();
		}
		os::Printer::log("Could not load effect, effect disabled", ELL_ERROR);
		if (effect)
			effect->Release();
		return false;
	}
	pEffects.push_back(SD3D9Effect(Driver, m_effectProgram, IO, effect, idx, !m_isObject));
	return true;
}

bool CD3D9EffectMaterialRenderer::initializeTechnique(u32 deviceCount)
{
	for (u32 idx = 0; idx < deviceCount; ++idx)
	{
		if (pEffects[idx].isDXEffectValid())
		{
			if (!setEffectTechniqueForDevice(idx, pEffects[idx].getCurrentTechniqueName().c_str()))
			{
				os::Printer::log("Could not preset the used technique.", ELL_ERROR);
				return false;
			}
		}
	}
	
	return true;
}

void CD3D9EffectMaterialRenderer::registerCallbackAndMaterial(s32& outMaterialTypeNr)
{
	if (CallBack)
		CallBack->grab();
	//!register the new effect renderer
	outMaterialTypeNr = Driver->addMaterialEffectRenderer(this);
	m_matNum = outMaterialTypeNr;
}

void CD3D9EffectMaterialRenderer::cleanup()
{
	for(u32 idy = 0; idy < pEffects.size(); ++idy)
	{
		pEffects[idy].Release();
	}
	pEffects.clear();
}

bool CD3D9EffectMaterialRenderer::OnEvent(SEvent event)
{
	if (event.EventType != EET_MOUSE_INPUT_EVENT && 
		(event.MouseInput.Event != EMIE_LMOUSE_PRESSED_DOWN || 
		event.MouseInput.Event != EMIE_RMOUSE_PRESSED_DOWN))
		return false;

	u32 mtime = os::Timer::getTime();

	switch(event.MouseInput.Event)
	{
	case EMIE_LMOUSE_LEFT_UP:
		m_leftMouse[2] = 0.0f;
		break;
	case EMIE_LMOUSE_PRESSED_DOWN:
		m_leftMouse[2] = 1.0f;
		m_leftMouse[3] = (float)mtime;
		break;
	case EMIE_RMOUSE_LEFT_UP:
		m_rightMouse[2] = 0.0f;
		break;
	case EMIE_RMOUSE_PRESSED_DOWN:
		m_rightMouse[2] = 1.0f;
		m_rightMouse[3] = (float)mtime;
		break;
	}
	core::dimension2d<u32> ssize = Driver->getScreenSize();
	m_leftMouse[0] = (float)(event.MouseInput.X / (f32)ssize.Width);
	m_leftMouse[1] = (float)(event.MouseInput.Y / (f32)ssize.Height);
	m_rightMouse[0] = m_leftMouse[0];
	m_rightMouse[1] = m_leftMouse[1];
	return true;
}

bool CD3D9EffectMaterialRenderer::setEffectTechniqueForDevice(u32 deviceIdx, const c8* name)
{
	if (pEffects[deviceIdx].isDXEffectValid())
	{
		if (FAILED(pEffects[deviceIdx].m_Effect->SetTechnique(name)))
		{
			os::Printer::log("Could not set technique", name, ELL_ERROR);
			return false;
		}
		pEffects[deviceIdx].selectCurrentTechnique(name);
	}
	return true;
}

bool CD3D9EffectMaterialRenderer::setEffectTechnique(const c8* name)
{
	if (!setEffectTechniqueForDevice(deviceIndex, name))
		return false;
	for (u32 idx = 0; idx < pEffects.size(); ++idx)
	{
		if (idx != deviceIndex)
			pEffects[idx].selectCurrentTechnique(name);
	}
	return true;
}

//! sets a variable in the shader. 
bool CD3D9EffectMaterialRenderer::setEffectValue(const c8* name, const f32* data, int count)
{
	if(pEffects[deviceIndex].isDXEffectValid())
	{
		if(FAILED(pEffects[deviceIndex].m_Effect->SetFloatArray(name, data, count)))
		{
			os::Printer::log("Could not set setEffectValue", name, ELL_ERROR);
			return false;
		}
	}
	return true;
}

//! Sets an effect string.
bool CD3D9EffectMaterialRenderer::setEffectString(const c8* name, const c8* data)
{
	if(pEffects[deviceIndex].isDXEffectValid())
	{
		if(FAILED(pEffects[deviceIndex].m_Effect->SetString(name, data)))
		{
			os::Printer::log("Could not set setEffectString", name, ELL_ERROR);
			return false;
		}
	}
	return true;
}

bool CD3D9EffectMaterialRenderer::setEffectTexture(const c8* name, video::ITexture* texture)
{
	if (texture)
		return setEffectTexture(name, ((CD3D9Texture*)texture)->getDX9Texture());
	return false;
}

bool CD3D9EffectMaterialRenderer::setEffectSurface(const c8* name, IDirect3DSurface9* surface)
{
	if (surface)
	{
		void* pContainer = NULL;
		IDirect3DTexture9* pTexture = NULL;
		HRESULT hr = surface->GetContainer(IID_IDirect3DTexture9, &pContainer);
		if (SUCCEEDED(hr) && pContainer)
		{
			pTexture = (IDirect3DTexture9*)pContainer;
			((IDirect3DTexture9*)pTexture)->AddRef();
		}
		if (pTexture)
			return setEffectTexture(name, pTexture);
	}
	return false;
}

bool CD3D9EffectMaterialRenderer::setEffectTexture(const c8* name, IDirect3DBaseTexture9* texture)
{
	if(pEffects[deviceIndex].isDXEffectValid())
	{
		if(FAILED(pEffects[deviceIndex].m_Effect->SetTexture(name, texture)))
		{
			os::Printer::log("Could not set setEffectTexture", name, ELL_ERROR);
			return false;
		}
	}
	return true;
}

//! Called every time before a new bunch of geometry is being drawn using this material with
bool CD3D9EffectMaterialRenderer::OnSetConstant(IEffectMaterialRendererServices* service)
{
	if(pEffects[deviceIndex].isDXEffectValid())
	{
		preSetConstants();
		if(CallBack)
			CallBack->OnSetValues(service, UserData);
	}
	return true;
}

void CD3D9EffectMaterialRenderer::preSetConstants()
{
	setScriptGlobals(pEffects[deviceIndex]);

	for(u32 idx = 0; idx < pEffects[deviceIndex].m_textures.size(); ++idx)
	{
		if (pEffects[deviceIndex].m_textures[idx].isType(SD3D9TextureToName::DIRECT3D_TEXTURE)) {
			if (!setEffectTexture(pEffects[deviceIndex].m_textures[idx].m_name.c_str(), pEffects[deviceIndex].m_textures[idx].m_texture))
			{
				os::Printer::log("Automatic effect texture set failed", pEffects[deviceIndex].m_textures[idx].m_name.c_str(), ELL_ERROR);
			}
		}
		else if (pEffects[deviceIndex].m_textures[idx].isType(SD3D9TextureToName::IRRLICHT_TEXTURE)) {
			if (!setEffectTexture(pEffects[deviceIndex].m_textures[idx].m_name.c_str(), pEffects[deviceIndex].m_textures[idx].m_targetTexture))
			{
				os::Printer::log("Automatic effect texture set failed", pEffects[deviceIndex].m_textures[idx].m_name.c_str(), ELL_ERROR);
			}
		}
		else if (pEffects[deviceIndex].m_textures[idx].isType(SD3D9TextureToName::DIRECT3D_SURFACE)) {
			if (!setEffectSurface(pEffects[deviceIndex].m_textures[idx].m_name.c_str(), pEffects[deviceIndex].m_textures[idx].m_surface))
			{
				os::Printer::log("Automatic effect surface set failed", pEffects[deviceIndex].m_textures[idx].m_name.c_str(), ELL_ERROR);
			}
		}
	}
	commitChanges();
}

//! Call to reset all states
bool CD3D9EffectMaterialRenderer::resetEffect()
{
	if(pEffects[deviceIndex].isDXEffectValid())
		if(FAILED(pEffects[deviceIndex].m_Effect->OnResetDevice()))
		{
			os::Printer::log("The reset of the effect failed.", pEffects[deviceIndex].getCurrentTechniqueName().c_str(), ELL_ERROR);
			return false;
		}
	return true;
}

bool CD3D9EffectMaterialRenderer::getSpecifiedLight(video::E_LIGHT_TYPE _type, int _num, video::SLight &_light)
{
	const s32 lc = Driver->getRenderPipeline()->getLightList().size();
	if (lc <= 0)
		return false;
	s32 currLight = 0;
	for (s32 idx = 0; idx < lc; ++idx)
	{
		if (_type == ((scene::ILightSceneNode*)Driver->getRenderPipeline()->getLightList()[idx])->getLightType())
		{
			if (_num == currLight++) {
				_light = ((scene::ILightSceneNode*)Driver->getRenderPipeline()->getLightList()[idx])->getLightData();
				return true;
			}
		}
	}
	_light = ((scene::ILightSceneNode*)Driver->getRenderPipeline()->getLightList()[0])->getLightData();
	return true;
}

void CD3D9EffectMaterialRenderer::setLightPosition(SD3D9BaseGlobalTweakable* bgt, const core::matrix4& view, const core::matrix4& world, const video::SLight& light)
{
	//TODO: this impl is not right because only spot and directional lights works correctly
	//      point lights does not work because they are beams glow to all directions
	//video::SLight sl = Driver->getDynamicLight(0);
	//core::matrix4 m;
	//m.buildCameraLookAtMatrixLH(sl.Position, sl.Position + (sl.Direction*sl.Radius), core::vector3df(0.0f, 1.0f, 0.0f));
	//setNodeEffectValue(tmpEGT.m_varName.c_str(), &m[0], 16);

	core::vector3df pos = light.Position;
	switch (bgt->getSpaceType())
	{
	case EELS_VIEW:
		view.transformVect(pos);
		break;
	case EELS_WORLD:
		world.transformVect(pos);
		break;
	}
	setEffectValue(bgt->getName().c_str(), &pos.X, sizeof(float) * 3);
}

void CD3D9EffectMaterialRenderer::setCameraPosition(SD3D9BaseGlobalTweakable* bgt, const core::matrix4& view, const core::matrix4& world, scene::ICameraSceneNode* node)
{
	core::vector3df pos = node->getAbsolutePosition();
	switch (bgt->getSpaceType())
	{
	case EELS_VIEW:
		view.transformVect(pos);
		break;
	case EELS_WORLD:
		world.transformVect(pos);
		break;
	}
	setEffectValue(bgt->getName().c_str(), &pos.X, sizeof(float) * 3);
}

void CD3D9EffectMaterialRenderer::setLightDirection(SD3D9BaseGlobalTweakable* bgt, const core::matrix4& view, const core::matrix4& world, const video::SLight& light)
{
	core::vector3df dir = light.Direction;
	switch (bgt->getSpaceType())
	{
	case EELS_VIEW:
		view.transformVect(dir);
		break;
	case EELS_WORLD:
		world.transformVect(dir);
		break;
	}
	dir.normalize();
	setEffectValue(bgt->getName().c_str(), &dir.X, sizeof(float) * 3);
}

void CD3D9EffectMaterialRenderer::setCameraDirection(SD3D9BaseGlobalTweakable* bgt, const core::matrix4& view, const core::matrix4& world, scene::ICameraSceneNode* node)
{
	const core::vector3df pos = node->getAbsolutePosition();
	core::vector3df dir = (node->getTarget() - pos);
	switch (bgt->getSpaceType())
	{
	case EELS_VIEW:
		view.transformVect(dir);
		break;
	case EELS_WORLD:
		world.transformVect(dir);
		break;
	}
	dir.normalize();
	setEffectValue(bgt->getName().c_str(), &dir.X, sizeof(float) * 3);
}

//! Helper: Set a matrix value
void CD3D9EffectMaterialRenderer::setMatrixValue(const c8* name, const core::matrix4& matrix)
{
	setEffectValue(name, matrix.pointer(), 16);
}

//! Helper: Set a transposed matrix
void CD3D9EffectMaterialRenderer::setMatrixTranspose(const c8* name, const core::matrix4& matrix)
{
	core::matrix4 transposed = matrix.getTransposed();
	setEffectValue(name, transposed.pointer(), 16);
}

//! Helper: Set an inverted matrix
void CD3D9EffectMaterialRenderer::setMatrixInverse(const c8* name, const core::matrix4& matrix)
{
	core::matrix4 inverted = matrix;
	if (inverted.makeInverse())
	{
		setEffectValue(name, inverted.pointer(), 16);
	}
}

//! Helper: Set an inverted and transposed matrix
void CD3D9EffectMaterialRenderer::setMatrixInverseTranspose(const c8* name, const core::matrix4& matrix)
{
	core::matrix4 inverted = matrix;
	if (inverted.makeInverse())
	{
		core::matrix4 transposed = inverted.getTransposed();
		setEffectValue(name, transposed.pointer(), 16);
	}
}

//! Helper: Handle light color properties (Diffuse, Specular, Ambient)
void CD3D9EffectMaterialRenderer::handleLightColor(SD3D9BaseGlobalTweakable* bgt, const video::SLight& light, video::E_GlobalTweakableSemanticTypes colorType)
{
	const float* colorPtr = nullptr;
	switch (colorType)
	{
		case EGTT_Diffuse:
		case EGTT_Color:
			colorPtr = &light.DiffuseColor.r;
			break;
		case EGTT_Specular:
			colorPtr = &light.SpecularColor.r;
			break;
		case EGTT_Ambient:
			colorPtr = &light.AmbientColor.r;
			break;
		default:
			return;
	}
	if (colorPtr)
	{
		setEffectValue(bgt->getName().c_str(), colorPtr, sizeof(float) * 4);
	}
}

//! Helper: Handle material color properties (Diffuse, Specular, Ambient, Emissive)
void CD3D9EffectMaterialRenderer::handleMaterialColor(SD3D9BaseGlobalTweakable* bgt, const D3DMATERIAL9& material, video::E_GlobalTweakableSemanticTypes colorType)
{
	const float* colorPtr = nullptr;
	u32 count = sizeof(float) * 4;
	
	switch (colorType)
	{
		case EGTT_Diffuse:
		case EGTT_Color:
			colorPtr = &material.Diffuse.r;
			break;
		case EGTT_Specular:
			colorPtr = &material.Specular.r;
			break;
		case EGTT_Ambient:
			colorPtr = &material.Ambient.r;
			break;
		case EGTT_Emission:
		case EGTT_Emissive:
			colorPtr = &material.Emissive.r;
			break;
		case EGTT_Opacity:
			colorPtr = &material.Diffuse.a;
			count = sizeof(float);
			break;
		case EGTT_Power:
		case EGTT_SpecularPower:
			colorPtr = &material.Power;
			count = sizeof(float);
			break;
		default:
			return;
	}
	
	if (colorPtr)
	{
		setEffectValue(bgt->getName().c_str(), colorPtr, count);
	}
}

//! Sets all global tweakable and none tweakables parameters
void CD3D9EffectMaterialRenderer::setScriptGlobals(SD3D9Effect _efData)
{
	core::matrix4 world = Driver->getTransform(video::ETS_WORLD);
	core::matrix4 view = Driver->getTransform(video::ETS_VIEW);
	core::matrix4 projection = Driver->getTransform(video::ETS_PROJECTION);
	video::SLight light;

	// Cache material - only fetch once if needed
	D3DMATERIAL9 material;
	bool materialFetched = false;
	auto getMaterial = [&]() -> const D3DMATERIAL9& {
		if (!materialFetched) {
			Driver->getExposedVideoData().D3D9.D3DDev9->GetMaterial(&material);
			materialFetched = true;
		}
		return material;
	};

	// Cache camera - only fetch once if needed
	scene::ICameraSceneNode* cachedCamera = nullptr;
	bool cameraFetched = false;
	auto getCamera = [&]() -> scene::ICameraSceneNode* {
		if (!cameraFetched) {
			cachedCamera = Driver->getRenderPipeline()->getActiveCamera();
			cameraFetched = true;
		}
		return cachedCamera;
	};

	// Cached matrices for lazy evaluation
	CachedMatrices matrices(world, view, projection);

	for(u32 idx = 0; idx < _efData.m_globalTweakables.size(); ++idx)
	{
		SD3D9BaseGlobalTweakable *bgt = _efData.m_globalTweakables[idx];
		
		switch(bgt->getSemanticType())
		{
			/**
			 * Light related
			 */
			case EGTT_Position:
				if (bgt->getType() == EEGTT_LIGHT && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					setLightPosition(bgt, view, world, light);
				}
				else if (bgt->getType() == EEGTT_CAMERA)
				{
					scene::ICameraSceneNode* node = getCamera();
					if (node)
					{
						setCameraPosition(bgt, view, world, node);
					}
				}
				break;
			case EGTT_Direction:
				if (bgt->getType() == EEGTT_LIGHT && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					setLightDirection(bgt, view, world, light);
				}
				else if (bgt->getType() == EEGTT_CAMERA)
				{
					scene::ICameraSceneNode* node = getCamera();
					if (node)
					{
						setCameraDirection(bgt, view, world, node);
					}
				}
				break;
			case EGTT_Diffuse:
			case EGTT_Color:
				if (bgt->getType() == EEGTT_LIGHT && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					handleLightColor(bgt, light, bgt->getSemanticType());
				}
				else if(bgt->getType() == EEGTT_MATERIAL)
				{
					handleMaterialColor(bgt, getMaterial(), bgt->getSemanticType());
				}
				break;
			case EGTT_Specular:
				if (bgt->getType() == EEGTT_LIGHT && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					handleLightColor(bgt, light, EGTT_Specular);
				}
				else if(bgt->getType() == EEGTT_MATERIAL)
				{
					handleMaterialColor(bgt, getMaterial(), EGTT_Specular);
				}
				break;
			case EGTT_Ambient:
				if (bgt->getType() == EEGTT_LIGHT && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					handleLightColor(bgt, light, EGTT_Ambient);
				}
				else if(bgt->getType() == EEGTT_MATERIAL)
				{
					handleMaterialColor(bgt, getMaterial(), EGTT_Ambient);
				}
				break;
			case EGTT_Power:
			case EGTT_SpecularPower:
			case EGTT_Opacity:
			case EGTT_Emission:
			case EGTT_Emissive:
				if(bgt->getType() == EEGTT_MATERIAL)
				{
					handleMaterialColor(bgt, getMaterial(), bgt->getSemanticType());
				}
				break;
			case EGTT_ConstantAttenuation:
			case EGTT_LinearAttenuation:
			case EGTT_QuadraticAttenuation:
				if (bgt->getType() == EEGTT_LIGHT && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					const float* attenuationPtr = nullptr;
					if (bgt->getSemanticType() == EGTT_ConstantAttenuation)
						attenuationPtr = &light.Attenuation.X;
					else if (bgt->getSemanticType() == EGTT_LinearAttenuation)
						attenuationPtr = &light.Attenuation.Y;
					else
						attenuationPtr = &light.Attenuation.Z;
					
					setEffectValue(bgt->getName().c_str(), attenuationPtr, sizeof(float));
				}
				break;
			case EGTT_FallOffAngle:
			case EGTT_FallOffExponent:
				if (bgt->getType() == EEGTT_LIGHT && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					if (bgt->getSemanticType() == EGTT_FallOffAngle)
					{
						const f32 Theta = light.InnerCone * 2.0f * core::DEGTORAD;
						const f32 Phi = light.OuterCone * 2.0f * core::DEGTORAD;
						const f32 foa = (Phi/2)-(Theta/2);
						setEffectValue(bgt->getName().c_str(), &foa, sizeof(float));
					}
					else
					{
						setEffectValue(bgt->getName().c_str(), &light.Falloff, sizeof(float));
					}
				}
				break;
			case EGTT_Refraction:
			case EGTT_RenderDepthStencilTarget:
			case EGTT_RenderColorTarget:
			case EGTT_DiffuseMap:
			case EGTT_SpecularMap:
			case EGTT_Normal:
			case EGTT_EnvMap:
			case EGTT_EnvironmentNormal:
				// Not implemented yet
				break;

			case EGTT_ViewPortPixelSize:
				{
					irr::core::dimension2d<u32> ts = Driver->getCurrentRenderTargetSize();
					const float2 targetSize = {(f32)ts.Width, (f32)ts.Height};
					setEffectValue(bgt->getName().c_str(),&targetSize[0], sizeof(float) * 2);
				}
				break;

			/**
			 * Transform/Location related
			 */
			case EGTT_World:
				if (bgt->isLight() && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					core::matrix4 worldMatrix = CD3D9EffectMatrixHelper::getWorldMatrixByLightInfo(light);
					setMatrixValue(bgt->getName().c_str(), worldMatrix);
				}
				else if (!bgt->isLight()) {
					setMatrixValue(bgt->getName().c_str(), world);
				}
				break;
			case EGTT_View:
				if (bgt->isLight() && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					core::matrix4 viewMatrix = CD3D9EffectMatrixHelper::getViewMatrixByLightInfo(light);
					setMatrixValue(bgt->getName().c_str(), viewMatrix);
				}
				else if (!bgt->isLight()) {
					setMatrixValue(bgt->getName().c_str(), view);
				}
				break;
			case EGTT_Projection:
				if (bgt->isLight() && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					core::matrix4 projectionMatrix = CD3D9EffectMatrixHelper::getProjectionMatrixByLightInfo(light);
					setMatrixValue(bgt->getName().c_str(), projectionMatrix);
				}
				else if (!bgt->isLight())
				{
					setMatrixValue(bgt->getName().c_str(), projection);
				}
				break;
			case EGTT_WorldView:
				setMatrixValue(bgt->getName().c_str(), matrices.getWorldView());
				break;
			case EGTT_ViewProjection:
				if (bgt->isLight() && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{					
					const core::matrix4 viewMatrix = CD3D9EffectMatrixHelper::getViewMatrixByLightInfo(light);
					const core::matrix4 projectionMatrix = CD3D9EffectMatrixHelper::getProjectionMatrixByLightInfo(light);

					core::matrix4 viewProjectionMatrix = projectionMatrix * viewMatrix;
					setMatrixValue(bgt->getName().c_str(), viewProjectionMatrix);
				}
				else if (!bgt->isLight())
				{
					setMatrixValue(bgt->getName().c_str(), matrices.getViewProjection());
				}
				break;
			case EGTT_WorldViewProjection:
				setMatrixValue(bgt->getName().c_str(), matrices.getWorldViewProjection());
				break;
			case EGTT_WorldInverse:
				setMatrixInverse(bgt->getName().c_str(), world);
				break;
			case EGTT_ViewInverse:
				setMatrixInverse(bgt->getName().c_str(), view);
				break;
			case EGTT_ProjectionInverse:
				setMatrixInverse(bgt->getName().c_str(), projection);
				break;
			case EGTT_WorldViewInverse:
				setMatrixInverse(bgt->getName().c_str(), matrices.getWorldView());
				break;
			case EGTT_ViewProjectionInverse:
				setMatrixInverse(bgt->getName().c_str(), matrices.getViewProjection());
				break;
			case EGTT_WorldViewProjectionInverse:
				setMatrixInverse(bgt->getName().c_str(), matrices.getWorldViewProjection());
				break;
			case EGTT_WorldTranspose:
				setMatrixTranspose(bgt->getName().c_str(), world);
				break;
			case EGTT_ViewTranspose:
				setMatrixTranspose(bgt->getName().c_str(), view);
				break;
			case EGTT_ProjectionTranspose:
				setMatrixTranspose(bgt->getName().c_str(), projection);
				break;
			case EGTT_WorldViewTranspose:
				setMatrixTranspose(bgt->getName().c_str(), matrices.getWorldView());
				break;
			case EGTT_ViewProjectionTranspose:
				setMatrixTranspose(bgt->getName().c_str(), matrices.getViewProjection());
				break;
			case EGTT_WorldViewProjectionTranspose:
				setMatrixTranspose(bgt->getName().c_str(), matrices.getWorldViewProjection());
				break;
			case EGTT_WorldInverseTranspose:
				setMatrixInverseTranspose(bgt->getName().c_str(), world);
				break;
			case EGTT_ViewInverseTranspose:
				setMatrixInverseTranspose(bgt->getName().c_str(), view);
				break;
			case EGTT_ProjectionInverseTranspose:
				setMatrixInverseTranspose(bgt->getName().c_str(), projection);
				break;
			case EGTT_WorldViewInverseTranspose:
				setMatrixInverseTranspose(bgt->getName().c_str(), matrices.getWorldView());
				break;
			case EGTT_ViewProjectionInverseTranspose:
				setMatrixInverseTranspose(bgt->getName().c_str(), matrices.getViewProjection());
				break;
			case EGTT_WorldViewProjectionInverseTranspose:
				setMatrixInverseTranspose(bgt->getName().c_str(), matrices.getWorldViewProjection());
				break;
			case EGTT_Transform:
				{
					core::matrix4 transposedWorld = world.getTransposed();
					setEffectValue(bgt->getName().c_str(), transposedWorld.pointer(), 16);
				}
				break;
			case EGTT_LightPosition:
				if (bgt->getType() == EEGTT_LIGHT && getSpecifiedLight(bgt->getLightType(), bgt->m_objEnum, light))
				{
					setEffectValue(bgt->getName().c_str(), &light.Position.X, sizeof(float)*3);
				}
				break;
			case EGTT_CameraPosition: 
				{
					scene::ICameraSceneNode* node = getCamera();
					if (node)
					{
						setCameraPosition(bgt, view, world, node);
					}
				}
				break;

			/**
			 * others
			 */
			//timing
			case EGTT_Time:
			case EGTT_ElapsedTime:
				{				
					f32 time = ((float)os::Timer::getTime())/1000.0f;
					setEffectValue(bgt->getName().c_str(), &time, sizeof(float));
				}
				break;
			case EGTT_StandardsGlobal:
			case EGTT_Height:
			case EGTT_UnitScale:
			case EGTT_ResetPulse:
				// Not implemented
				break;
			
			//mouse interaction
			case EGTT_MousePosition:
				{
					irr::core::position2d<s32> cursorPosition = Driver->getIrrlichtDevice()->getCursorControl()->getPosition();
					const float2 pos = { (float)cursorPosition.X, (float)cursorPosition.Y };
					setEffectValue(bgt->getName().c_str(), pos, sizeof(float)*2);
				}
				break;
			case EGTT_LeftMouseDown:
				{
					setEffectValue(bgt->getName().c_str(), m_leftMouse, sizeof(float)*4);
					m_leftMouse[2] = 0.0f;
				}
				break;
			case EGTT_RightMouseDown:
				{
					setEffectValue(bgt->getName().c_str(), m_rightMouse, sizeof(float)*4);
					m_rightMouse[2] = 0.0f;
				}
				break;
		};
	}
}


s32 CD3D9EffectMaterialRenderer::getPassCount()
{
	return pEffects[deviceIndex].getCurrentTechnique().m_pass.size();
}


u32 CD3D9EffectMaterialRenderer::getPassId(s32 _idx)
{
	return pEffects[deviceIndex].getCurrentTechnique().m_pass[_idx].m_id;
}

//! Call to start an effect 
bool CD3D9EffectMaterialRenderer::beginEffect(u32& passCount)
{
	// Using current technique
	// Begin           starts active technique
	// BeginPass       begins a pass
	// CommitChanges   updates changes to any set calls in the pass. This should be called before
	//                 any DrawPrimitive call to d3d
	// EndPass         ends a pass
	// End             ends active technique
	if (pEffects[deviceIndex].isDXEffectValid())
	{
		//pEffects[deviceIndex].colorFillAllRTTextures(video::SColor(0, 0, 0, 0));
		if (FAILED(pEffects[deviceIndex].m_Effect->Begin(&passCount, 0)))
		{
			os::Printer::log("Could not set beginEffect", ELL_ERROR);
			return false;
		}
	}
	return true;
}

//! Call to end an effect 
bool CD3D9EffectMaterialRenderer::endEffect()
{
	if (pEffects[deviceIndex].isDXEffectValid())
	{
		if (FAILED(pEffects[deviceIndex].m_Effect->End()))
		{
			os::Printer::log("Could not set endEffect", ELL_ERROR);
			return false;
		}
		m_currentPass = -1;
	}
	return true;
}

//! Call to render an effect pass
bool CD3D9EffectMaterialRenderer::beginPass()
{
	if (pEffects[deviceIndex].isDXEffectValid() 
		&& m_currentPass != -1)
	{
		u32 pass = m_currentPass;
		if (FAILED(pEffects[deviceIndex].m_Effect->BeginPass(pass)))
		{
			os::Printer::log("Could not set beginPass", ELL_ERROR);
			return false;
		}
	}
	return true;
}

bool CD3D9EffectMaterialRenderer::commitChanges()
{
	if (!pEffects[deviceIndex].isDXEffectValid() 
		|| FAILED(pEffects[deviceIndex].m_Effect->CommitChanges()))
	{
		os::Printer::log("Could not commit changes", ELL_ERROR);
		return false;
	}
	return true;
}

//! Call to swap the rendererd effect to the render pipeline
bool CD3D9EffectMaterialRenderer::endPass()
{
	if (pEffects[deviceIndex].isDXEffectValid())
	{
		if (FAILED(pEffects[deviceIndex].m_Effect->EndPass()))
		{
			os::Printer::log("Could not set endPass", ELL_ERROR);
			return false;
		}
	}
	return true;
}


//! Call to execute the script
//! Returns the output texture produced by the effect (or NULL if rendering to backbuffer)
video::ITexture* CD3D9EffectMaterialRenderer::executeEffect(scene::IRenderPipeline* renderPipeline, video::ITexture *oldTex)
{
	if(!pEffects[deviceIndex].isDXEffectValid() || !renderPipeline)
		return NULL;

	SD3D9EffectTechnique tech = pEffects[deviceIndex].getCurrentTechnique();

	video::ITexture* texture = oldTex;
	video::ITexture* outputTexture = NULL;
	u32 passCnt = 0;
	if (!beginEffect(passCnt))
		return NULL;
	
	bool isCubeMapRendering = false;
	video::ITexture* targetTexture = nullptr;
	core::stringc textureName = "";

	for(u32 idx = 0; idx < tech.m_techniqueDesc.m_scrLoop.size(); ++idx)
	{	
		SD3D9EffectScriptLoop scriptLoopCmd = tech.m_techniqueDesc.m_scrLoop[idx];

		if(!scriptLoopCmd.m_clearDepthID.empty() && !oldTex)
		{
			setClearDepth(scriptLoopCmd.m_clearDepth);
		} 
		else if(!scriptLoopCmd.m_clearColorID.empty() && !oldTex)
		{
			setClearColor(scriptLoopCmd.m_clearColor);
		}
		else if (scriptLoopCmd.m_depthRenderTargetTexture.hasChanged()) {
			continue;
		}
		else if(scriptLoopCmd.m_colorRenderTargetTexture.hasChanged())
		{
			textureName = scriptLoopCmd.m_colorRenderTargetTexture.m_textureName;

			// Get target texture (or use oldTex as fallback)
			targetTexture = texture;
			if (!textureName.empty())
			{
				targetTexture = pEffects[deviceIndex].getTargetTexture(textureName);
			}

			// Check if target texture is a cube map
			if (!textureName.empty() && targetTexture && static_cast<CD3D9Texture*>(targetTexture)->isCubeMap())
			{
				os::Printer::log("=== DETECTED CUBE MAP TEXTURE ===", textureName.c_str(), ELL_INFORMATION);
				isCubeMapRendering = true;
			}
			else
			{
				// === NORMAL 2D TEXTURE RENDERING ===
				setTargetTexture(textureName, texture);
				if (!textureName.empty())
				{
					outputTexture = pEffects[deviceIndex].getTargetTexture(textureName);
				}
			}
			continue;
		}
		else if(scriptLoopCmd.m_isExternalColor)
		{
			if(!oldTex)
			{
				renderPipeline->processPipelineScene();
			}
		} 
		else if(scriptLoopCmd.m_techniquePass.isValid() )
		{
			if (isCubeMapRendering) {
				// === CUBE MAP RENDERING ===
				os::Printer::log("=== EXECUTING CUBE MAP PASS ===", ELL_INFORMATION);
				renderCubeMapPass(renderPipeline, targetTexture, scriptLoopCmd);

				// Set output texture for effect chaining
				outputTexture = targetTexture;

				// Important: Also set the cube map as shader parameter
				if (!textureName.empty())
				{
					IDirect3DBaseTexture9* baseTexture = static_cast<CD3D9Texture*>(targetTexture)->getDX9Texture();
					if (baseTexture)
						setEffectTexture(textureName.c_str(), baseTexture);
				}
				isCubeMapRendering = false;				
				targetTexture = nullptr;
			}
			else
			{
				char buf[256];
				sprintf(buf, "=== EXECUTING NORMAL PASS (Pass #%d) ===", scriptLoopCmd.m_techniquePass.m_passNr);
				os::Printer::log(buf, ELL_INFORMATION);
				executePassScript(scriptLoopCmd.m_techniquePass.m_passNr, renderPipeline);
			}
		}
	}

	endEffect();
	return outputTexture;
}

E_PassDrawType CD3D9EffectMaterialRenderer::executePassScript(u32 pass, scene::IRenderPipeline* renderPipeline, video::ITexture* oldTex)
{
	if(pEffects[deviceIndex].getCurrentTechnique().m_pass.size() <= pass || renderPipeline == NULL)
		return EFDT_DUMMY;
	m_currentPass = pass;
	ID3DXEffect* effect = pEffects[deviceIndex].m_Effect;
	SD3D9EffectPass effectPass = pEffects[deviceIndex].getCurrentTechnique().m_pass[m_currentPass];
	for(u32 idx = 0; idx < effectPass.m_desc.m_scrLoop.size(); ++idx)
	{
		SD3D9EffectScriptLoop scriptLoopCmd = effectPass.m_desc.m_scrLoop[idx];

		if(scriptLoopCmd.m_isRenderPort)
		{
			setRenderPort(renderPipeline, effect, scriptLoopCmd.m_renderPortID);
			continue;
		} else if(!scriptLoopCmd.m_clearDepthID.empty() && oldTex == NULL)
		{
			setClearDepth(effectPass.m_desc.m_scrLoop[idx].m_clearDepth);
			continue;
		}
		else if(!scriptLoopCmd.m_clearColorID.empty() && oldTex == NULL)
		{
			setClearColor(scriptLoopCmd.m_clearColor);
			continue;
		}
		else if (scriptLoopCmd.m_depthRenderTargetTexture.m_hasTextureChanged) {
			continue;
		}
		else
		if(scriptLoopCmd.m_colorRenderTargetTexture.m_hasTextureChanged)
		{
			setTargetTexture(scriptLoopCmd.m_colorRenderTargetTexture.m_textureName, oldTex);
			continue;
		}
		else if (scriptLoopCmd.m_isExternalColor)
		{
			renderPipeline->processPipelineScene();
			continue;
		}
		else if (scriptLoopCmd.m_drawType == EFDT_DUMMY)
		{
			continue;
		}
		else if((scriptLoopCmd.m_drawType == EFDT_SCENE) ||
		   (scriptLoopCmd.m_drawType == EFDT_GEOMETRY && effectPass.m_desc.isSceneEffect()))
		{
			SceneGeometryPass = true;
			renderPipeline->processPipelineScene(); // maybe not right
			SceneGeometryPass = false;
		}
		else if(scriptLoopCmd.m_drawType == EFDT_BUFFER)
		{
			renderPipeline->drawOffScreenQuad();
		}
		else if(scriptLoopCmd.m_drawType == EFDT_GEOMETRY &&
		   !effectPass.m_desc.isSceneEffect())
		{
			renderPipeline->drawCurrentObject();
		}
	}
	return effectPass.m_desc.m_drawType;
}

void CD3D9EffectMaterialRenderer::renderCubeMapPass(scene::IRenderPipeline* renderPipeline, video::ITexture* cubeMapTexture, const SD3D9EffectScriptLoop& scriptLoopCmd)
{
	if (!cubeMapTexture || !renderPipeline)
	{
		os::Printer::log("renderCubeMapPass: Invalid parameters", ELL_ERROR);
		return;
	}

	// Check if we need a point light for cube map rendering
	video::SLight light;
	bool hasPointLight = getSpecifiedLight(video::ELT_POINT, 0, light);

	if (!hasPointLight || light.Type != video::ELT_POINT)
	{
		os::Printer::log("Cube map rendering requires a point light in the scene", ELL_WARNING);
		// Fallback: Use camera position as light position
		scene::ICameraSceneNode* cam = renderPipeline->getActiveCamera();
		if (cam)
		{
			light.Position = cam->getAbsolutePosition();
			light.Radius = cam->getFarValue();
		}
		else
		{
			os::Printer::log("No camera available for cube map rendering", ELL_ERROR);
			return;
		}
	}
	
	// Save current render state
	IDirect3DSurface9* oldRenderTarget = NULL;
	IDirect3DSurface9* oldDepthStencil = NULL;
	D3DVIEWPORT9 oldViewport;
	core::matrix4 oldView = Driver->getTransform(video::ETS_VIEW);
	core::matrix4 oldProj = Driver->getTransform(video::ETS_PROJECTION);

	CD3D9Driver* d3dDriver = static_cast<CD3D9Driver*>(Driver);
	IDirect3DDevice9* device = d3dDriver->getExposedVideoData().D3D9.D3DDev9;

	device->GetRenderTarget(0, &oldRenderTarget);
	device->GetDepthStencilSurface(&oldDepthStencil);
	device->GetViewport(&oldViewport);

	// Compute projection matrix once (same for all faces)
	core::matrix4 projection = CD3D9EffectMatrixHelper::getProjectionMatrixByLightInfo(light);

	m_isNewRenderTarget = true;
	// Render all 6 cube map faces
	for (int face = 0; face < 6; ++face)
	{
		// 1. Compute view matrix for this face
		core::matrix4 view = CD3D9EffectMatrixHelper::getCubeMapViewMatrix(light.Position, face);

		// 2. Set cube map face as render target
		if (!d3dDriver->setCubeMapFaceRenderTarget(cubeMapTexture, face, true, true, SColor(255, 255, 255, 255)))
		{
			char buf[256];
			sprintf(buf, "Failed to set cube map face %d as render target", face);
			os::Printer::log(buf, cubeMapTexture->getName().getPath().c_str(), ELL_ERROR);
			continue;
		}

		// 3. Set view and projection matrices
		Driver->setTransform(video::ETS_VIEW, view);
		Driver->setTransform(video::ETS_PROJECTION, projection);

		// 4. Execute the pass (e.g., "ShadowPass" from technique script)
		if (scriptLoopCmd.m_techniquePass.isValid())
		{
			executePassScript(scriptLoopCmd.m_techniquePass.m_passNr, renderPipeline, NULL);
			printf("Rendered cube map face %d of 6\n", face +1);
		}
		else
		{
			os::Printer::log("Cube map rendering: No valid pass found in script", ELL_WARNING);
		}
	}

	// Restore render state
	if (oldRenderTarget)
	{
		device->SetRenderTarget(0, oldRenderTarget);
		oldRenderTarget->Release();
	}
	if (oldDepthStencil)
	{
		device->SetDepthStencilSurface(oldDepthStencil);
		oldDepthStencil->Release();
	}
	device->SetViewport(&oldViewport);

	// CRITICAL: Restore original view/projection matrices BEFORE next pass!
	Driver->setTransform(video::ETS_VIEW, oldView);
	Driver->setTransform(video::ETS_PROJECTION, oldProj);

	// Mark transformation as changed for next render
	d3dDriver->setTransformation3DChanged();
}

void CD3D9EffectMaterialRenderer::resetViewPortPixelSize()
{
	irr::core::dimension2d<u32> ts = Driver->getCurrentRenderTargetSize();
	float2 targetSize = { (f32)ts.Width, (f32)ts.Height };
	setValueBySemanticName("VIEWPORTPIXELSIZE", &targetSize[0], sizeof(float) * 2);
}

void CD3D9EffectMaterialRenderer::setClearColor(const float4& color)
{
	video::SColor col(
		static_cast<s32>(color[3] * 255.0f + 0.5f),
		static_cast<s32>(color[0] * 255.0f + 0.5f),
		static_cast<s32>(color[1] * 255.0f + 0.5f),
		static_cast<s32>(color[2] * 255.0f + 0.5f)
	);
	Driver->clearBuffer(true, false, col);
}

void CD3D9EffectMaterialRenderer::setClearDepth(float depth)
{
	Driver->clearBuffer(false, true, video::SColor(0, 0, 0, 0), depth);
}

void CD3D9EffectMaterialRenderer::setTargetTexture(const core::stringc& textureName, video::ITexture* validTexture)
{
	video::ITexture* texture = validTexture;
	if (!textureName.empty())
	{
		if (!texture)
			texture = pEffects[deviceIndex].getTargetTexture(textureName);
		if (texture)
		{
			if (m_isNewRenderTarget)
			{
				if (!Driver->setRenderTarget(0))
				{
					os::Printer::log("Could not uset the render target before set a new one.", ELL_ERROR);
				}
				m_isNewRenderTarget = false;
			}
			if (Driver->setRenderTarget(texture, false, false))
			{
				m_isNewRenderTarget = true;
				IDirect3DBaseTexture9* baseTexture = ((CD3D9Texture*)texture)->getDX9Texture();
				if (baseTexture)
					setEffectTexture(textureName.c_str(), baseTexture);
				resetViewPortPixelSize();
			}
			else
			{
				os::Printer::log("Could not set a new render target.", ELL_ERROR);
			}
		}
		else
		{
			os::Printer::log("Get render target texture failed.", textureName.c_str(), ELL_ERROR);
		}
	}
	else
	{
		if (m_isNewRenderTarget)
		{
			if (!Driver->setRenderTarget(0))
			{
				os::Printer::log("Could not uset the render target.", ELL_ERROR);
			}
			m_isNewRenderTarget = false;
			resetViewPortPixelSize();
		}
	}
}

void CD3D9EffectMaterialRenderer::setRenderPort(scene::IRenderPipeline* renderPipeline, ID3DXEffect* effect, const core::stringc& portId)
{
	scene::ICameraSceneNode* cam = renderPipeline->getActiveCamera();
	if (!portId.empty())
	{
		if (cam)
		{
			m_cameraInfo.setCamera(cam);

			core::vector3df newcpos;
			core::vector3df newctar;

			if (Driver->getRenderPipeline()->getLightList().size() > 0)
			{
				bool found = false;
				for (s32 idx = 0; idx < (s32)Driver->getRenderPipeline()->getLightList().size(); ++idx)
				{
					scene::ILightSceneNode* lightNode = ((scene::ILightSceneNode*)Driver->getRenderPipeline()->getLightList()[idx]);
					if (lightNode->getLightType() == ELT_SPOT ||
						lightNode->getLightType() == ELT_DIRECTIONAL)
					{
						found = true;
						newcpos = lightNode->getLightData().Position;
						core::vector3df lightdir = lightNode->getLightData().Direction;
						lightdir.normalize();
						newctar = lightNode->getLightData().Position + (lightdir * lightNode->getLightData().Radius);
						break;
					}
				}
				if (!found)
				{
					scene::ILightSceneNode* lightNode = ((scene::ILightSceneNode*)Driver->getRenderPipeline()->getLightList()[0]);
					newcpos = lightNode->getLightData().Position;
					core::vector3df lightdir = lightNode->getLightData().Direction;
					lightdir.normalize();
					newctar = lightNode->getLightData().Position + (lightdir * lightNode->getLightData().Radius);
				}
			}
			else
			{
				D3DXHANDLE dxh = CD3D9EffectReader::getParameterBySemantic(effect, "Position");
				if (dxh)
				{
					float3 lpos;
					effect->GetFloatArray(dxh, &lpos[0], sizeof(float) * 3);
					newcpos = core::vector3df(lpos[0], lpos[1], lpos[2]);
				}
				dxh = CD3D9EffectReader::getParameterBySemantic(effect, "Direction");
				if (dxh)
				{
					float3 lpos;
					core::vector3df lightdir;
					effect->GetFloatArray(dxh, &lpos[0], sizeof(float) * 3);
					lightdir = core::vector3df(lpos[0], lpos[1], lpos[2]);
					lightdir.normalize();
					newctar = newcpos + (lightdir * cam->getFarValue());
				}
				else
				{
					newctar = newcpos + core::vector3df(0.0f, 0.0f, 2.0f);
				}
			}

			core::vector3df upVector(0.0f, 1.0f, 0.0f);
			core::vector3df right = upVector.crossProduct(newctar - newcpos);
			right.normalize();
			upVector = (newctar - newcpos).crossProduct(right);
			cam->setTarget(newctar);
			cam->setPosition(newcpos);
			cam->setUpVector(upVector);
			cam->updateAbsolutePosition();
		}
	}
	else
	{
		if (cam)
		{
			m_cameraInfo.updateCamera(cam);			
		}
	}
}

EffectPassType CD3D9EffectMaterialRenderer::getEffectPassType()
{
	return pEffects[deviceIndex].getEffectPassType();
}

bool CD3D9EffectMaterialRenderer::isParamWithSemanticName(const core::stringc &_name)
{
	if(!pEffects[deviceIndex].isDXEffectValid())
		return false;
	ID3DXEffect* effect = pEffects[deviceIndex].m_Effect;
	return CD3D9EffectReader::getParameterBySemantic(effect, _name);
}

bool CD3D9EffectMaterialRenderer::setValueBySemanticName(const core::stringc &_name, float *val, u32 count)
{
	if(!pEffects[deviceIndex].isDXEffectValid())
		return false;
	ID3DXEffect* effect = pEffects[deviceIndex].m_Effect;
	D3DXHANDLE hand = CD3D9EffectReader::getParameterBySemantic(effect, _name);
	if(!hand) 
		return false;
	
	if(FAILED(effect->SetValue(hand, val, count))) {
		os::Printer::log("Could not set the value by semantic id.", _name.c_str(), ELL_ERROR);
		return false;
	}
	return true;
}

//! Set a texure by the semantic name.
void CD3D9EffectMaterialRenderer::setTextureBySemanticName(const core::stringc &_name, IDirect3DBaseTexture9 *_texture)
{
	if(!pEffects[deviceIndex].isDXEffectValid())
		return;
	ID3DXEffect* effect = pEffects[deviceIndex].m_Effect;
	D3DXHANDLE hand = CD3D9EffectReader::getParameterBySemantic(effect, _name);
	if (!hand)
		return;

	if(FAILED(effect->SetTexture(hand, _texture)))
		os::Printer::log("Could not set the texture by semantic id.", _name.c_str(), ELL_ERROR);
}

//! Set a string by the semantic name.
void CD3D9EffectMaterialRenderer::setStringBySemanticName(const core::stringc &_name, const core::stringc &_val)
{
	if(!pEffects[deviceIndex].isDXEffectValid())
		return;
	ID3DXEffect* effect = pEffects[deviceIndex].m_Effect;
	D3DXHANDLE hand = CD3D9EffectReader::getParameterBySemantic(effect, _name);
	if (!hand)
		return;

	core::stringc val = _val;
	if(FAILED(effect->SetString(hand, _val.c_str())))
		os::Printer::log("Could not set the string by semantic id.", _name.c_str(), ELL_ERROR);
}

void CD3D9EffectMaterialRenderer::setValueByHandle(D3DXHANDLE _hndl, float *val, u32 count)
{
	if(!pEffects[deviceIndex].isDXEffectValid() || _hndl == NULL)
		return;
	ID3DXEffect* effect = pEffects[deviceIndex].m_Effect;
	
	if(FAILED(effect->SetValue(_hndl, val, count)))
	{
		os::Printer::log("Could not set the value by handle.", ELL_ERROR);
		return;
	}
}

//! Set a texure by the semantic name.
void CD3D9EffectMaterialRenderer::setTextureByHandle(D3DXHANDLE _hndl, IDirect3DBaseTexture9 *_texture)
{
	if(!pEffects[deviceIndex].isDXEffectValid() || _hndl == NULL)
		return;
	ID3DXEffect* effect = pEffects[deviceIndex].m_Effect;

	if(FAILED(effect->SetTexture(_hndl, _texture)))
	{
		os::Printer::log("Could not set the texture by handle.", ELL_ERROR);
		return;
	}
}

//! Set a string by the semantic name.
void CD3D9EffectMaterialRenderer::setStringByHandle(D3DXHANDLE _hndl, const core::stringc &_val)
{
	if(!pEffects[deviceIndex].isDXEffectValid() || _hndl == NULL)
		return;
	ID3DXEffect* effect = pEffects[deviceIndex].m_Effect;
	
	if(FAILED(effect->SetString(_hndl, _val.c_str())))
	{
		os::Printer::log("Could not set the string by handle.", ELL_ERROR);
		return;
	}
}

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
} // end namespace video
} // end namespace irr
