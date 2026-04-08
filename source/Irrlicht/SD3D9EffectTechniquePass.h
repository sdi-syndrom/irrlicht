#ifndef __S_D3D9_EFFECT_TECHNIQUE_PASS_H_INCLUDED__
#define __S_D3D9_EFFECT_TECHNIQUE_PASS_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrString.h"

namespace irr
{
	namespace video
	{
		struct SD3D9EffectTechniquePass
		{
		public:
			SD3D9EffectTechniquePass()
				: m_passNr(0)
				, m_passID(0)
				, m_isSet(false)
				, m_passName("")
			{
			}
			SD3D9EffectTechniquePass(const core::stringc& _passName)
				: m_passNr(0)
				, m_passID(0)
				, m_isSet(false)
				, m_passName(_passName)
			{
			}
			SD3D9EffectTechniquePass(const SD3D9EffectTechniquePass& _other)
				: m_passNr(_other.m_passNr)
				, m_passID(_other.m_passID)
				, m_isSet(_other.m_isSet)
				, m_passName(_other.m_passName)
			{
			}
			~SD3D9EffectTechniquePass()
			{
			}
			SD3D9EffectTechniquePass& operator=(const SD3D9EffectTechniquePass& _other)
			{
				if (this != &_other) {
					m_passNr = _other.m_passNr;
					m_passID = _other.m_passID;
					m_isSet = _other.m_isSet;
					m_passName = _other.m_passName;
				}
				return *this;
			}

			const bool isValid() const
			{
				return m_passName.size() > 0;
			}

			void setId(u32 _id, u32 _index)
			{
				m_passNr = _id;
				m_passID = _index;
				m_isSet = true;
			}

			bool			m_isSet;
			u32				m_passNr;
			u32				m_passID; //internal index to get the right pass
			core::stringc	m_passName;
		};
	} //end namespace video
} //end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_TECHNIQUE_PASS_H_INCLUDED__