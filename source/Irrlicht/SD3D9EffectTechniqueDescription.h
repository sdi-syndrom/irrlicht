#ifndef __S_D3D9_EFFECT_TECHNIQUE_DESCRIPTION_H_INCLUDED__
#define __S_D3D9_EFFECT_TECHNIQUE_DESCRIPTION_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrArray.h"
#include "irrString.h"
#include "SD3D9EffectBaseDescription.h"

namespace irr
{
	namespace video
	{

		struct SD3D9EffectTechniqueDescription : public SD3D9EffectBaseDescription
		{
		public:
			SD3D9EffectTechniqueDescription()
				: SD3D9EffectBaseDescription()
			{
			}
			SD3D9EffectTechniqueDescription(const core::stringc& _scriptClass, const core::stringc& _scriptOrder, const core::stringc& _scriptOutput, const core::stringc& _script)
				: SD3D9EffectBaseDescription(_scriptClass, _scriptOrder, _scriptOutput, _script)
			{
			}
			SD3D9EffectTechniqueDescription(const SD3D9EffectTechniqueDescription& _other)
				: SD3D9EffectBaseDescription(_other)
			{
			}
			void setPassIDsByName(const core::stringc& _name, u32 _id, u32 _index)
			{
				for (u32 idx = 0; idx < m_scrLoop.size(); ++idx)
				{
					if (m_scrLoop[idx].ifPassThenSet(_name, _id, _index))
						break;
				}
			}
			const ETP_Desc getType() const
			{
				return ETPD_TECHNIQUE;
			}
		};
	}
}

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_TECHNIQUE_DESCRIPTION_H_INCLUDED__
