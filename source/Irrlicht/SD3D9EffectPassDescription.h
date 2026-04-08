#ifndef __S_D3D9_EFFECT_PASS_DESCRIPTION_H_INCLUDED__
#define __S_D3D9_EFFECT_PASS_DESCRIPTION_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrString.h"
#include "SD3D9EffectBaseDescription.h"

namespace irr
{
	namespace video
	{
		struct SD3D9EffectPassDescription : public SD3D9EffectBaseDescription
		{
		public:
			SD3D9EffectPassDescription()
				: SD3D9EffectBaseDescription()
			{
			}
			SD3D9EffectPassDescription(const core::stringc& _script, bool _isSceneEffect)
				: SD3D9EffectBaseDescription(_script, _isSceneEffect)
			{
			}
			SD3D9EffectPassDescription(const SD3D9EffectPassDescription& _other)
				: SD3D9EffectBaseDescription(_other)
			{
			}
			const ETP_Desc getType() const
			{
				return ETPD_PASS;
			}
		};

	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_PASS_DESCRIPTION
