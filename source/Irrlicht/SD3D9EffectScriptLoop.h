#ifndef __S_D3D9_EFFECT_SCRIPT_LOOP_H_INCLUDED__
#define __S_D3D9_EFFECT_SCRIPT_LOOP_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrArray.h"
#include "irrString.h"

#include "D3D9EffectTypes.h"
#include "SD3D9EffectTextureState.h"
#include "SD3D9EffectTechniquePass.h"

namespace irr
{
	namespace video
	{
		struct SD3D9EffectScriptLoop
		{
		public:
			SD3D9EffectScriptLoop()
				: m_loopBegin(-1)
				, m_techniquePass()
				, m_colorRenderTargetTexture()
				, m_depthRenderTargetTexture()
				, m_isExternalColor(false)
				, m_loopCnt(0)
				, m_loopIdx(0)
				, m_loopCntID("")
				, m_loopIdxID("")
				, m_clearColor{ 0.0, 0.0, 0.0, 0.0 }
				, m_clearDepth(1.0)
				, m_clearColorID("")
				, m_clearDepthID("")
				, m_drawType(EFDT_DUMMY)
				, m_renderPortID("")
				, m_isRenderPort(false)
				, m_renderPortCamPos{ 0.0, 0.0, 0.0 }
			{
			}
			SD3D9EffectScriptLoop(const SD3D9EffectScriptLoop& _other)
				: m_loopBegin(_other.m_loopBegin)
				, m_techniquePass(_other.m_techniquePass)
				, m_colorRenderTargetTexture(_other.m_colorRenderTargetTexture)
				, m_depthRenderTargetTexture(_other.m_depthRenderTargetTexture)
				, m_isExternalColor(_other.m_isExternalColor)
				, m_loopCnt(_other.m_loopCnt)
				, m_loopIdx(_other.m_loopIdx)
				, m_loopCntID(_other.m_loopCntID)
				, m_loopIdxID(_other.m_loopIdxID)
				, m_clearColor{ _other.m_clearColor[0], _other.m_clearColor[1], _other.m_clearColor[2], _other.m_clearColor[3] }
				, m_clearDepth(_other.m_clearDepth)
				, m_clearColorID(_other.m_clearColorID)
				, m_clearDepthID(_other.m_clearDepthID)
				, m_drawType(_other.m_drawType)
				, m_renderPortID(_other.m_renderPortID)
				, m_isRenderPort(_other.m_isRenderPort)
				, m_renderPortCamPos{ _other.m_renderPortCamPos[0], _other.m_renderPortCamPos[1], _other.m_renderPortCamPos[2] }
			{
			}
			SD3D9EffectScriptLoop& operator=(const SD3D9EffectScriptLoop& _other) {
				if (this != &_other) {
					m_loopBegin = _other.m_loopBegin;
					m_techniquePass = _other.m_techniquePass;
					m_colorRenderTargetTexture = _other.m_colorRenderTargetTexture;
					m_depthRenderTargetTexture = _other.m_depthRenderTargetTexture;
					m_isExternalColor = _other.m_isExternalColor;
					m_loopCnt = _other.m_loopCnt;
					m_loopIdx = _other.m_loopIdx;
					m_loopCntID = _other.m_loopCntID;
					m_loopIdxID = _other.m_loopIdxID;
					memcpy_s(m_clearColor, sizeof(float4), _other.m_clearColor, sizeof(float4));
					m_clearDepth = _other.m_clearDepth;
					m_clearColorID = _other.m_clearColorID;
					m_clearDepthID = _other.m_clearDepthID;
					m_drawType = _other.m_drawType;
					m_renderPortID = _other.m_renderPortID;
					m_isRenderPort = _other.m_isRenderPort;
					memcpy_s(m_renderPortCamPos, sizeof(float3), _other.m_renderPortCamPos, sizeof(float3));
				}
				return *this;
			}
			~SD3D9EffectScriptLoop()
			{
			}
			/**
			* TODO IMPLEMENT AN ASSIGNMENT OPERATOR
			*/
			bool isValid()
			{
				if (!m_loopCntID.empty())
					return true;
				if (!m_loopIdxID.empty())
					return true;
				if (m_techniquePass.isValid())
					return true;
				if (m_colorRenderTargetTexture.m_hasTextureChanged)
					return true;
				if (m_depthRenderTargetTexture.m_hasTextureChanged)
					return true;
				if (m_isExternalColor)
					return true;
				if (!m_clearColorID.empty())
					return true;
				if (!m_clearDepthID.empty())
					return true;
				if (m_drawType != EFDT_DUMMY)
					return true;
				if (!m_renderPortID.empty())
					return true;
				if (m_isRenderPort)
					return true;
				return false;
			}

			bool ifPassThenSet(const core::stringc& _name, u32 _id, u32 _index)
			{
				if (m_techniquePass.m_passName.equals_ignore_case(_name)) {
					m_techniquePass.setId(_id, _index);
					return true;
				}
				return false;
			}

			s32									 m_loopBegin;
			SD3D9EffectTechniquePass			 m_techniquePass;
			SD3D9EffectTextureState				 m_colorRenderTargetTexture;
			SD3D9EffectTextureState				 m_depthRenderTargetTexture;
			bool								 m_isExternalColor;

			s32									 m_loopCnt;
			s32									 m_loopIdx;
			core::stringc						 m_loopCntID;
			core::stringc						 m_loopIdxID;

			float4								 m_clearColor;
			f32									 m_clearDepth;
			core::stringc						 m_clearColorID;
			core::stringc						 m_clearDepthID;
			E_PassDrawType						 m_drawType;

			core::stringc						 m_renderPortID;
			bool								 m_isRenderPort;
			float3								 m_renderPortCamPos;
		};

	}
}
#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_SCRIPT_LOOP_H_INCLUDED__