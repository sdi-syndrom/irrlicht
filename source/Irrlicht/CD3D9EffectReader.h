// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#ifndef __C_D3D9_EFFECT_READER_H_INCLUDED__
#define __C_D3D9_EFFECT_READER_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include <d3dx9effect.h>
#include "irrArray.h"
#include "irrString.h"
#include "irrMap.h"
#include "D3D9EffectTypes.h"
#include "CD3D9EffectFormatHelper.h"
#include "SD3D9EffectGlobalTweakableAnnotation.h"
#include "SD3D9GlobalTweakables.h"

namespace irr
{
	namespace video
	{
		struct STextureObjectInformation
		{
			core::stringc m_name;
			E_ShaderTextureType m_type;
			STextureObjectInformation() : m_name(""), m_type(STT_DUMMY) {}
			STextureObjectInformation(const core::stringc& _name, E_ShaderTextureType _type) : m_name(_name), m_type(_type) {}
		};

		class CD3D9EffectReader
		{
		private:
			CD3D9EffectReader()
			{};
			~CD3D9EffectReader()
			{};
			static bool isValidTexture(D3DXPARAMETER_TYPE _type) {
				return _type == D3DXPT_TEXTURE ||
					_type == D3DXPT_TEXTURE1D ||
					_type == D3DXPT_TEXTURE2D ||
					_type == D3DXPT_TEXTURE3D ||
					_type == D3DXPT_TEXTURECUBE;
			}
		public:
			//! A helper to read out the description of an effect.
			//! The description contains the count of parameters, functions and techniques.
			static bool readEffectDescription(ID3DXEffect* effect, D3DXEFFECT_DESC& pDesc)
			{
				if (!effect)
					return false;
				return SUCCEEDED(effect->GetDesc(&pDesc));
			}

			//! A helper to read out the description of a parameter.
			static bool readParameterDescription(ID3DXEffect* effect, D3DXHANDLE paramHandle, D3DXPARAMETER_DESC& pDesc)
			{
				if (!effect || !paramHandle)
					return false;
				return SUCCEEDED(effect->GetParameterDesc(paramHandle, &pDesc));
			}

			//! A helper to read out the description of a parameter by parameter index (global yet).
			static bool readIndexedParameterDescription(ID3DXEffect* effect, u32 parameterIndex, D3DXHANDLE& paramHandle, D3DXPARAMETER_DESC& pDesc)
			{
				if (!effect)
					return false;
				paramHandle = effect->GetParameter(NULL, parameterIndex);
				return SUCCEEDED(effect->GetParameterDesc(paramHandle, &pDesc));
			}

			//! A Helper to read out the name of a parameter.
			static core::stringc getParameterNameByHandle(ID3DXEffect* effect, D3DXHANDLE paramHandle)
			{
				D3DXPARAMETER_DESC pDesc;
				if (!readParameterDescription(effect, paramHandle, pDesc))
					return "";
				return pDesc.Name;
			}

			static D3DXHANDLE getParameterBySemantic(ID3DXEffect* _effect, core::stringc _name)
			{
				if (!_effect)
					return NULL;
				D3DXHANDLE parameterHandle = _effect->GetParameterBySemantic(NULL, _name.c_str());
				if (parameterHandle)
					return parameterHandle;
				_name.make_lower();
				parameterHandle = _effect->GetParameterBySemantic(NULL, _name.c_str());
				if (parameterHandle)
					return parameterHandle;
				_name.make_upper();
				return _effect->GetParameterBySemantic(NULL, _name.c_str());
			}

			static bool readTechniqueDescription(ID3DXEffect* effect, D3DXHANDLE techiqueHandle, D3DXTECHNIQUE_DESC& pDesc)
			{
				if (!effect || !techiqueHandle)
					return false;
				return SUCCEEDED(effect->GetTechniqueDesc(techiqueHandle, &pDesc));
			}

			//! A helper to read out the description of a parameter.
			static bool readPassDescription(ID3DXEffect* effect, D3DXHANDLE passHandle, D3DXPASS_DESC& pDesc)
			{
				if (!effect || !passHandle)
					return false;
				return SUCCEEDED(effect->GetPassDesc(passHandle, &pDesc));
			}

			//!A helper to determine if the given parameter is a texture object
			static STextureObjectInformation getTextureObjectInformation(ID3DXEffect* effect, D3DXHANDLE pHandle)
			{
				D3DXPARAMETER_DESC pDesc;
				if (!readParameterDescription(effect, pHandle, pDesc))
					return STextureObjectInformation();

				CD3D9EffectFormatHelper help;

				if (pDesc.Class == D3DXPC_OBJECT)
				{
					if (isValidTexture(pDesc.Type))
					{
						core::array<SD3D9EffectGlobalTweakableAnnotation> annotations = getAnnotations(effect, pHandle, pDesc.Annotations);
						for (u32 idx = 0; idx < annotations.size(); ++idx) {
							if (annotations[idx].isName("format")) {
								if (help.isDepthFormat(annotations[idx].m_valueToCompare))
									return STextureObjectInformation(pDesc.Name, STT_DEPTH_STENCIL_TARGET);
								else
									return STextureObjectInformation(pDesc.Name, STT_RENDER_COLOR_TARGET);
							}
							if (annotations[idx].isName("resourcename")) {
								return STextureObjectInformation(pDesc.Name, STT_STANDARD_TEXTURE);
							}
							if (annotations[idx].isName("function")) {
								return STextureObjectInformation(pDesc.Name, STT_FUNCTION_TEXTURE);
							}
						}
					}
				}
				return STextureObjectInformation(pDesc.Name, STT_DUMMY);
			}

			//!A helper to determine if there is an annotation
			static bool isEffectAnnotation(ID3DXEffect* effect)
			{
				if (!effect)
					return false;

				D3DXEFFECT_DESC pDesc;
				return readEffectDescription(effect, pDesc) && pDesc.Creator;
			}

			//!A helper to determine if there is an annotation
			static bool isParameterAnnotation(ID3DXEffect* effect, D3DXHANDLE pHandle)
			{
				if (!effect || !pHandle)
					return false;

				D3DXPARAMETER_DESC pDesc;
				return readParameterDescription(effect, pHandle, pDesc) && pDesc.Annotations > 0;
			}

			//!A helper to determine if there is an annotation
			static bool isTechniqueAnnotation(ID3DXEffect* effect, D3DXHANDLE pHandle)
			{
				if (!effect || !pHandle)
					return false;
				D3DXTECHNIQUE_DESC pDesc;
				return readTechniqueDescription(effect, pHandle, pDesc) && pDesc.Annotations > 0;
			}

			//!A helper to determine if there is an annotation
			static bool isPassAnnotation(ID3DXEffect* effect, D3DXHANDLE pHandle)
			{
				if (!effect || !pHandle)
					return false;
				D3DXPASS_DESC pDesc;
				return readPassDescription(effect, pHandle, pDesc) && pDesc.Annotations > 0;
			}

			//! A helper to find a specified "string" annotation by a name and returns the value.
			static const core::array<SD3D9EffectGlobalTweakableAnnotation> getAnnotations(ID3DXEffect* effect, D3DXHANDLE pHandle, UINT _annotationsCount)
			{
				core::array<SD3D9EffectGlobalTweakableAnnotation> result;

				if (!effect || !pHandle)
					return result;

				for (UINT aidx = 0; aidx < _annotationsCount; ++aidx) {
					D3DXPARAMETER_DESC ppdesc;
					D3DXHANDLE strHandle = effect->GetAnnotation(pHandle, aidx);
					if (readParameterDescription(effect, strHandle, ppdesc)) {
						LPCSTR val;
						if (SUCCEEDED(effect->GetString(strHandle, &val))) {
							result.push_back(SD3D9EffectGlobalTweakableAnnotation(ppdesc.Name, val));
						}
					}
				}
				return result;
			}

			static D3DXHANDLE getAnnotationByName(ID3DXEffect* effect, D3DXHANDLE pHandle, core::stringc _name)
			{
				if (!effect || !pHandle)
					return NULL;
				D3DXHANDLE annotationHandle = effect->GetAnnotationByName(pHandle, _name.c_str());
				if (annotationHandle)
					return annotationHandle;

				_name.make_lower();
				annotationHandle = effect->GetAnnotationByName(pHandle, _name.c_str());
				if (annotationHandle)
					return annotationHandle;

				_name.make_upper();
				return effect->GetAnnotationByName(pHandle, _name.c_str());
			}

			//! A helper to find a specified "string" annotation by a name and returns the value.
			static bool findAnnotationString(ID3DXEffect* effect, D3DXHANDLE pHandle, const core::stringc& _name, core::stringc& _returnVal)
			{
				if (!effect || !pHandle)
					return false;

				D3DXHANDLE annotationHandle = getAnnotationByName(effect, pHandle, _name);
				LPCSTR val;
				//D3DXPT_STRING
				if (!annotationHandle ||
					FAILED(effect->GetString(annotationHandle, &val)))
					return false;

				_returnVal = val;

				return true;
			}
			//! A helper to find a specified "value" annotation by a name and returns the value.
			static bool findAnnotationValue(ID3DXEffect* effect, D3DXHANDLE pHandle, const core::stringc& _name, bool& _returnVal)
			{
				if (!effect || !pHandle)
					return false;
				constexpr bool fastFind = true;
				if (fastFind)
				{
					D3DXHANDLE multiHandle = getAnnotationByName(effect, pHandle, _name);
					D3DXPARAMETER_DESC pADesc;
					if (!multiHandle ||
						FAILED(effect->GetParameterDesc(multiHandle, &pADesc)))
						return false;

					if (pADesc.Type == D3DXPT_BOOL)
					{
						BOOL ret;
						if (FAILED(effect->GetBool(multiHandle, &ret)))
						{
							return false;
						}
						_returnVal = ret == TRUE;
						return true;
					}
					return false;
				}
				else
				{
					D3DXPARAMETER_DESC pDesc;
					if (!readParameterDescription(effect, pHandle, pDesc))
						return false;
					for (u32 idx = 0; idx < pDesc.Annotations; ++idx)
					{
						D3DXPARAMETER_DESC pADesc;
						D3DXHANDLE pAHandle = effect->GetAnnotation(pHandle, idx);
						if (pAHandle == NULL)
							continue;
						if (SUCCEEDED(effect->GetParameterDesc(pAHandle, &pADesc)))
						{
							if (pADesc.Type == D3DXPT_BOOL && _name.equals_ignore_case(pADesc.Name))
							{
								BOOL ret;
								if (SUCCEEDED(effect->GetBool(pAHandle, &ret))) {
									_returnVal = ret == TRUE;
									return true;
								}
								return false;
							}

						}
					}
					return false;
				}
			}
			//! A helper to find a specified "value" annotation by a name and returns the value.
			static bool findAnnotationValue(ID3DXEffect* effect, D3DXHANDLE pHandle, const core::stringc& _name, int& _returnVal)
			{
				if (!effect || !pHandle)
					return false;
				constexpr bool fastFind = true;
				if (fastFind)
				{
					D3DXHANDLE multiHandle = getAnnotationByName(effect, pHandle, _name);
					D3DXPARAMETER_DESC pADesc;
					if (!multiHandle ||
						FAILED(effect->GetParameterDesc(multiHandle, &pADesc)))
						return false;

					if (pADesc.Type == D3DXPT_INT)
					{
						if (SUCCEEDED(effect->GetInt(multiHandle, &_returnVal))) {
							return true;
						}
					}
					return false;
				}
				else
				{
					D3DXPARAMETER_DESC pDesc;
					if (!readParameterDescription(effect, pHandle, pDesc))
						return false;
					for (u32 idx = 0; idx < pDesc.Annotations; ++idx)
					{
						D3DXPARAMETER_DESC pADesc;
						D3DXHANDLE pAHandle = effect->GetAnnotation(pHandle, idx);
						if (pAHandle == NULL)
							continue;
						if (SUCCEEDED(effect->GetParameterDesc(pAHandle, &pADesc)))
						{
							if (pADesc.Type == D3DXPT_INT && _name.equals_ignore_case(pADesc.Name))
							{
								if (SUCCEEDED(effect->GetInt(pAHandle, &_returnVal))) {
									return true;
								}
								return false;
							}
						}
					}
					return false;
				}
			}
			//! A helper to find a specified "value" annotation by a name and returns the value.
			static bool findAnnotationValue(ID3DXEffect* effect, D3DXHANDLE pHandle, const core::stringc& _name, float& _returnVal)
			{
				if (!effect || !pHandle)
					return false;
				constexpr bool fastFind = true;
				if (fastFind)
				{
					D3DXHANDLE multiHandle = getAnnotationByName(effect, pHandle, _name);
					D3DXPARAMETER_DESC pADesc;
					if (!multiHandle ||
						FAILED(effect->GetParameterDesc(multiHandle, &pADesc)))
						return false;

					if (pADesc.Type == D3DXPT_FLOAT)
					{
						if (SUCCEEDED(effect->GetFloat(multiHandle, &_returnVal))) {
							return true;
						}
					}
					return false;
				}
				else
				{
					D3DXPARAMETER_DESC pDesc;
					if (!readParameterDescription(effect, pHandle, pDesc))
						return false;
					for (u32 idx = 0; idx < pDesc.Annotations; ++idx)
					{
						D3DXPARAMETER_DESC pADesc;
						D3DXHANDLE pAHandle = effect->GetAnnotation(pHandle, idx);
						if (pAHandle == NULL)
							continue;
						if (SUCCEEDED(effect->GetParameterDesc(pAHandle, &pADesc)))
						{
							if (pADesc.Type == D3DXPT_FLOAT && _name.equals_ignore_case(pADesc.Name))
							{
								if (SUCCEEDED(effect->GetFloat(pAHandle, &_returnVal))) {
									return true;
								}
								return false;
							}
						}
					}
					return false;
				}
			}
			//! A helper to find a specified "value" annotation by a name and returns the value.
			static bool findAnnotationValue(ID3DXEffect* effect, D3DXHANDLE pHandle, const core::stringc& _name, float* _returnVal)
			{
				if (effect == NULL || pHandle == NULL)
					return false;
				bool fastFind = true;
				if (fastFind)
				{
					D3DXPARAMETER_DESC pADesc;
					D3DXHANDLE vpHandle = getAnnotationByName(effect, pHandle, _name);

					if (vpHandle == NULL ||
						FAILED(effect->GetParameterDesc(vpHandle, &pADesc)) ||
						FAILED(effect->GetFloatArray(vpHandle, _returnVal, pADesc.Columns))) //can crash here boundary check
						return false;
					return true;
				}
				else
				{
					u32 idx = 0;
					D3DXPARAMETER_DESC pDesc;
					if (!readParameterDescription(effect, pHandle, pDesc))
						return false;

					for (idx = 0; idx < pDesc.Annotations; ++idx)
					{
						D3DXPARAMETER_DESC pADesc;
						D3DXHANDLE pAHandle = effect->GetAnnotation(pHandle, idx);
						if (pAHandle == NULL)
							continue;
						if (!SUCCEEDED(effect->GetParameterDesc(pAHandle, &pADesc)))
						{
							if (_name.equals_ignore_case(pADesc.Name))
							{
								if (SUCCEEDED(effect->GetFloatArray(pAHandle, _returnVal, pADesc.Columns))) //can crash here boundary check
									return true;
								return true;
							}
						}
					}
					return false;
				}
			}
			//! A helper to find a specified "value" annotation by a name and returns the value.
			static bool findAnnotationValue(ID3DXEffect* effect, D3DXHANDLE pHandle, const core::stringc& _name, int* _returnVal)
			{
				if (effect == NULL || pHandle == NULL)
					return false;
				bool fastFind = true;
				if (fastFind)
				{
					D3DXPARAMETER_DESC pADesc;
					D3DXHANDLE vpHandle = getAnnotationByName(effect, pHandle, _name);

					if (vpHandle == NULL ||
						FAILED(effect->GetParameterDesc(vpHandle, &pADesc)) ||
						FAILED(effect->GetIntArray(vpHandle, _returnVal, pADesc.Columns))) //can crash here boundary check
						return false;
					return true;
				}
				else
				{

					u32 idx = 0;
					D3DXPARAMETER_DESC pDesc;
					if (!readParameterDescription(effect, pHandle, pDesc))
						return false;

					for (idx = 0; idx < pDesc.Annotations; ++idx)
					{
						D3DXPARAMETER_DESC pADesc;
						D3DXHANDLE pAHandle = effect->GetAnnotation(pHandle, idx);
						if (pAHandle == NULL)
							continue;
						if (SUCCEEDED(effect->GetParameterDesc(pAHandle, &pADesc)))
						{
							if (_name.equals_ignore_case(pADesc.Name))
							{
								if (SUCCEEDED(effect->GetIntArray(pAHandle, _returnVal, pADesc.Columns))) //can crash here boundary check
									return true;
								return true;
							}
						}
					}
					return false;
				}
			}
		};

	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __C_D3D9_EFFECT_READER_H_INCLUDED__