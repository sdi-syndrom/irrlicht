#ifndef __C_D3D9_EFFECT_DETAIL_EXTRACTOR_H_INCLUDED__
#define __C_D3D9_EFFECT_DETAIL_EXTRACTOR_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include <d3dx9shader.h>
#include "irrString.h"
#include "irrArray.h"
#include "irrTypes.h"
#include "dimension2d.h"
#include "D3D9EffectTypes.h"
#include "SD3D9EffectGlobalTweakableAnnotation.h"
#include "SD3D9EffectScriptLoop.h"

namespace irr
{
	namespace video
	{
		class SD3D9Effect;
	
		class CD3D9EffectDetailExtractor
		{
	public:
		static bool extractEffectDetails(SD3D9Effect& effect);
	private:
		static void extractGlobalEffectMetadata(SD3D9Effect& effect, ID3DXEffect* dxEffect);
		static void addTechnique(SD3D9Effect& effect, const core::stringc& techniqueName, D3DXHANDLE pHandle);
		static void addPassToTechnique(SD3D9Effect& effect, const core::stringc& techniqueName, const core::stringc& passName, u32 idPass, D3DXHANDLE pHandle);
		static void processPassesForTechnique(SD3D9Effect& effect, ID3DXEffect* dxEffect, D3DXHANDLE hndT, const core::stringc& techniqueName, const D3DXTECHNIQUE_DESC& techniqueDesc);
		static void determineGlobalTweakablesBySemanticID(s32 typeId, SD3D9Effect& effect);
		static void createAndAddTweakable(E_EGTweakTypeGroup tweakTypeGroup, s32 typeId, const core::stringc& tweakableName, const core::stringc& objVal, const core::stringc& spVal, D3DXHANDLE handle, SD3D9Effect& effect);
		static core::stringc getAnnotationValue(const core::array<SD3D9EffectGlobalTweakableAnnotation>& annotations, const core::stringc& name);
		static void processGlobalTweakable(D3DXHANDLE paramHandle, const D3DXPARAMETER_DESC& paramDesc, s32 typeId, SD3D9Effect& effect);
		static bool readParameterDescription(ID3DXEffect* dxEffect, u32 index, D3DXHANDLE& handle, D3DXPARAMETER_DESC& paramDesc);
		static void updateScriptLoopClearValues(ID3DXEffect* dxEffect, D3DXHANDLE paramHandle, const char* paramName, core::array<SD3D9EffectScriptLoop>& scriptLoops);

		static const core::stringc createTexture(SD3D9Effect& effect, D3DXHANDLE pHandle);
		static bool createTargetTexture(SD3D9Effect& effect, D3DXHANDLE pHandle, const core::stringc& name);
		static bool createStandardTexture(SD3D9Effect& effect, D3DXHANDLE pHandle, const core::stringc& name);
		static bool createFunctionTexture(SD3D9Effect& effect, D3DXHANDLE pHandle, const core::stringc& name);

		//helper functions
		static core::dimension2d<u32> getTextureSizeFromAnnotation(SD3D9Effect& effect, D3DXHANDLE pHandle, const core::stringc& name);
		static D3DRESOURCETYPE getTextureTypeFromAnnotation(SD3D9Effect& effect, D3DXHANDLE pHandle);
		static D3DFORMAT getTextureFormatFromAnnotation(SD3D9Effect& effect, D3DXHANDLE pHandle);
		};
	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __C_D3D9_EFFECT_DETAIL_EXTRACTOR_H_INCLUDED__