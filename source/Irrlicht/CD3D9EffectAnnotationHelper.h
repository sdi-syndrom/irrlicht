// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#ifndef __C_D3D9_EFFECT_ANNOTATION_HELPER_H_INCLUDED__
#define __C_D3D9_EFFECT_ANNOTATION_HELPER_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrString.h"
#include "irrArray.h"
#include "SLight.h"
#include "SD3D9EffectGlobalTweakableAnnotation.h"
#include "D3D9EffectTypes.h"

namespace irr
{
	namespace video
	{
		class CD3D9EffectAnnotationHelper
		{
		public:
			static E_EGTweakTypeGroup getGlobalTweakableTypeGroup(
				E_GlobalTweakableSemanticTypes _type
				, const core::array<SD3D9EffectGlobalTweakableAnnotation>& _annotations
				, core::stringc& _objVal)
			{
				_objVal = "";
				if (_annotations.size() > 0)
				{
					for (u32 idx = 0; idx < _annotations.size(); ++idx)
					{
						if (_annotations[idx].isName("object") ||
							_annotations[idx].isName("frustum"))
						{
							_objVal = _annotations[idx].m_value;
							break;
						}
					}
				}
				switch (_type)
				{
				case EGTT_Position:
				case EGTT_Direction:
				case EGTT_Diffuse:
				case EGTT_Color: // alias for Diffuse
				case EGTT_Specular:
				case EGTT_Ambient:
				case EGTT_Power:
				case EGTT_SpecularPower:
				case EGTT_ConstantAttenuation:
				case EGTT_LinearAttenuation:
				case EGTT_QuadraticAttenuation:
				case EGTT_FallOffAngle:
				case EGTT_FallOffExponent:
				case EGTT_Emission:
				case EGTT_Emissive:
				case EGTT_Opacity:
				case EGTT_Refraction:
				{
					if (isType(_objVal, "camera"))
						return EEGTT_CAMERA;
					if (isType(_objVal, "light"))
						return EEGTT_LIGHT;
					return EEGTT_MATERIAL;
				}

				//texture related
				case EGTT_RenderDepthStencilTarget:
				case EGTT_RenderColorTarget:
				case EGTT_ViewPortPixelSize:
				case EGTT_DiffuseMap:
				case EGTT_SpecularMap:
				case EGTT_Normal:
				case EGTT_Environment:
				case EGTT_EnvMap:
				case EGTT_EnvironmentNormal:
				{
					return EEGTT_TEXTURE;
				}

				//transform/location related
				case EGTT_World:
				case EGTT_View:
				case EGTT_Projection:
				case EGTT_WorldView:
				case EGTT_ViewProjection:
				case EGTT_WorldViewProjection:
				case EGTT_WorldInverse:
				case EGTT_ViewInverse:
				case EGTT_ProjectionInverse:
				case EGTT_WorldViewInverse:
				case EGTT_ViewProjectionInverse:
				case EGTT_WorldViewProjectionInverse:
				case EGTT_WorldTranspose:
				case EGTT_ViewTranspose:
				case EGTT_ProjectionTranspose:
				case EGTT_WorldViewTranspose:
				case EGTT_ViewProjectionTranspose:
				case EGTT_WorldViewProjectionTranspose:
				case EGTT_WorldInverseTranspose:
				case EGTT_ViewInverseTranspose:
				case EGTT_ProjectionInverseTranspose:
				case EGTT_WorldViewInverseTranspose:
				case EGTT_ViewProjectionInverseTranspose:
				case EGTT_WorldViewProjectionInverseTranspose:
				case EGTT_Transform:
				case EGTT_LightPosition:
				case EGTT_CameraPosition:
				{
					return EEGTT_TRANSFORM;
				}

				//others
				case EGTT_StandardsGlobal:
				case EGTT_Height:
				case EGTT_UnitScale:
				{
					return EEGTT_OTHER;
				}

				/**
				 * Following Nvidia FXComposer specific...
				 */

				 //resetting view
				case EGTT_ResetPulse:
				{
					return EEGTT_RESET;
				}

				//mouse inter action
				case EGTT_MousePosition:
				case EGTT_LeftMouseDown:
				case EGTT_RightMouseDown:
				{
					return EEGTT_MOUSE;
				}

				//timing
				case EGTT_Time:
				case EGTT_ElapsedTime:
				{
					return EEGTT_TIMING;
				}
				default:
					return EEGTT_DUMMY;
				}
				return EEGTT_DUMMY;
			}

			static bool isType(core::stringc _annoVal, const core::stringc& _type)
			{
				if (_annoVal.empty())
					return false;
				_annoVal.make_lower();
				return _annoVal.find(_type.c_str()) != -1;
			}

			static bool determineEnumeration(core::stringc _annoVal, const core::stringc& _type, s32& _enum)
			{
				_enum = 0;
				if (_annoVal.empty())
					return false;

				if (!isType(_annoVal, _type))
					return false;

				_annoVal.make_lower();
				const s32 pos = _annoVal.find(_type.c_str()) + _type.size();

				//check if any information after the keyword
				if (pos < static_cast<s32>(_annoVal.size())) {
					sscanf_s(_annoVal.subString(pos, _annoVal.size() - pos).c_str(), "%d", &_enum);
				}
				return true;
			}
			static video::E_LIGHT_TYPE determineLightType(core::stringc _annoVal)
			{
				_annoVal.make_lower();
				if (_annoVal.find("point") >= 0)
				{
					return video::ELT_POINT;
				}
				else if (_annoVal.find("spot") >= 0)
				{
					return video::ELT_SPOT;
				}
				return video::ELT_DIRECTIONAL;
			}

			static bool determineLight(core::stringc _annoVal, video::E_LIGHT_TYPE& _type, s32& _enumLight)
			{
				if (!determineEnumeration(_annoVal, "light", _enumLight))
					return false;
				_type = determineLightType(_annoVal);
				return true;
			}
			static bool determineCamera(core::stringc _annoVal, s32& _enumCam)
			{
				if (!determineEnumeration(_annoVal, "camera", _enumCam))
					return false;
				return true;
			}
		};


	} //end namespace video
} //end namespace irr
#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif //__C_D3D9_EFFECT_ANNOTATION_HELPER_H_INCLUDED__