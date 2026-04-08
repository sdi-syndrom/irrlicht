#ifndef __C_EFFECT_NULL_H_INCLUDED__
#define __C_EFFECT_NULL_H_INCLUDED__

#include "IEffect.h"
#include "IVideoDriver.h"
#include "irrArray.h"
#include "IEffectMaterialRenderer.h"

#ifdef _MSC_VER
#pragma warning( disable: 4996)
#endif

namespace irr
{
	class IrrlichtDevice;

	namespace io
	{
		class IWriteFile;
		class IReadFile;
	} // end namespace io

	namespace video
	{
		class CNullEffect : public IEffect
		{
		public:
			CNullEffect(IVideoDriver* driver, IrrlichtDevice* device);
			virtual ~CNullEffect();
			virtual void applyEffect();

		protected:
			struct SMaterialRendererEffect
			{
				core::stringc Name;
				IEffectMaterialRenderer* Renderer;
			};

		private:
			IVideoDriver* Driver;
			IrrlichtDevice* Device;

			core::array<SMaterialRendererEffect> MaterialRenderersEffect;
			core::array<s32> PostSceneEffects;
			core::array<s32> StdSceneEffects;
			core::array<s32> PreSceneEffects;
		};
	} // end namespace video
} // end namespace irr

#endif // __C_EFFECT_NULL_H_INCLUDED__