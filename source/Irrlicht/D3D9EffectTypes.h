// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#ifndef __C_D3D9_EFFECT_TYPES_H_INCLUDED__
#define __C_D3D9_EFFECT_TYPES_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_
#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

namespace irr
{
	namespace video
	{
		enum E_GlobalTweakableSemanticTypes
		{
			EGTT_BEGIN = 0,
			EGTT_Position,
			EGTT_Direction,
			EGTT_Diffuse,
			EGTT_Color, // alias for Diffuse
			EGTT_Specular,
			EGTT_Ambient,
			EGTT_Power,
			EGTT_SpecularPower,
			EGTT_ConstantAttenuation,
			EGTT_LinearAttenuation,
			EGTT_QuadraticAttenuation,
			EGTT_FallOffAngle,
			EGTT_FallOffExponent,
			EGTT_Emission,
			EGTT_Emissive,
			EGTT_Opacity,
			EGTT_Refraction,

			//texture related
			EGTT_RenderDepthStencilTarget,
			EGTT_RenderColorTarget,
			EGTT_ViewPortPixelSize,
			EGTT_DiffuseMap,
			EGTT_SpecularMap,
			EGTT_Normal,
			EGTT_Environment,
			EGTT_EnvMap,
			EGTT_EnvironmentNormal,

			//transform/location related
			EGTT_World,
			EGTT_View,
			EGTT_Projection,
			EGTT_WorldView,
			EGTT_ViewProjection,
			EGTT_WorldViewProjection,
			EGTT_WorldInverse,
			EGTT_ViewInverse,
			EGTT_ProjectionInverse,
			EGTT_WorldViewInverse,
			EGTT_ViewProjectionInverse,
			EGTT_WorldViewProjectionInverse,
			EGTT_WorldTranspose,
			EGTT_ViewTranspose,
			EGTT_ProjectionTranspose,
			EGTT_WorldViewTranspose,
			EGTT_ViewProjectionTranspose,
			EGTT_WorldViewProjectionTranspose,
			EGTT_WorldInverseTranspose,
			EGTT_ViewInverseTranspose,
			EGTT_ProjectionInverseTranspose,
			EGTT_WorldViewInverseTranspose,
			EGTT_ViewProjectionInverseTranspose,
			EGTT_WorldViewProjectionInverseTranspose,
			EGTT_Transform,
			EGTT_LightPosition,
			EGTT_CameraPosition,

			//others
			EGTT_StandardsGlobal,
			EGTT_Height,
			EGTT_UnitScale,

			/**
			 * Following Nvidia FXComposer specific...
			 */

			 //resetting view
			EGTT_ResetPulse,

			//mouse inter action
			EGTT_MousePosition,
			EGTT_LeftMouseDown,
			EGTT_RightMouseDown,

			//timing
			EGTT_Time,
			EGTT_ElapsedTime,

			EGTT_END,
		};

		enum E_EffectLightMaterialSpace
		{
			EELS_WORLD,
			EELS_VIEW,
			EELS_OBJECT,
			EELS_MATERIAL,
		};

		enum E_EGTweakTypeGroup
		{
			EEGTT_DUMMY,
			EEGTT_TRANSFORM,
			EEGTT_CAMERA,
			EEGTT_MATERIAL,
			EEGTT_LIGHT,
			EEGTT_TEXTURE,
			EEGTT_OTHER,
			EEGTT_RESET,
			EEGTT_MOUSE,
			EEGTT_TIMING,
		};

		enum ETP_Desc
		{
			ETPD_DUMMY = 0,
			ETPD_EFFECT,
			ETPD_TECHNIQUE,
			ETPD_PASS,
			/*...*/
		};

		enum E_PassDrawType
		{
			EFDT_DUMMY = 0,
			EFDT_OBJECT,
			EFDT_SCENE,
			EFDT_BUFFER,
			EFDT_GEOMETRY,
			/*...*/
		};

		typedef float float2[2];
		typedef float float3[3];
		typedef float float4[4];

		enum E_ShaderTextureType
		{
			STT_DUMMY = 0,
			STT_STANDARD_TEXTURE,	//standard texture
			STT_RENDER_COLOR_TARGET,	//render color target
			STT_DEPTH_STENCIL_TARGET,   //depth stencil texture
			STT_FUNCTION_TEXTURE,    //function texture
			/*...*/
		};

	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __C_D3D9_EFFECT_TYPES_H_INCLUDED__