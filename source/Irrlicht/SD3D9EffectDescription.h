#ifndef __S_D3D9_EFFECT_DESCRIPTION_H_INCLUDED__
#define __S_D3D9_EFFECT_DESCRIPTION_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrArray.h"
#include "irrString.h"
#include "SD3D9EffectBaseDescription.h"
#include "D3D9EffectPassType.h"

namespace irr
{
	namespace video
	{
		struct SD3D9EffectDescription : public SD3D9EffectBaseDescription
		{
		public:
			SD3D9EffectDescription();
			SD3D9EffectDescription(const core::stringc& _scriptClass,
				const core::stringc& _scriptOrder,
				const core::stringc& _scriptOutput,
				const core::stringc& _script);
			SD3D9EffectDescription(const SD3D9EffectDescription& _other);
			~SD3D9EffectDescription();
			SD3D9EffectDescription& operator=(const SD3D9EffectDescription& _other);

			void checkScript(const core::stringc& _stringToParse);
			EffectPassType getEffectPassType();

			const bool isValidScript() const
			{
				return !m_currentTechniqueName.empty();
			}

			const ETP_Desc getType() const
			{
				return ETPD_EFFECT;
			}

			u32				m_currentTechniqueIndex;
			core::stringc	m_currentTechniqueName;
			core::array<core::stringc> m_allTechiqueNames;
		};

	} // end namespace video

} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_DESCRIPTION_H_INCLUDED__
