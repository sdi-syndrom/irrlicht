#ifndef __S_D3D9_EFFECT_PASS_H_INCLUDED__
#define __S_D3D9_EFFECT_PASS_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrString.h"
#include "SD3D9EffectPassDescription.h"

namespace irr
{
	namespace video
	{
		struct SD3D9EffectPass
		{
		public:
			SD3D9EffectPass()
				: m_name("")
				, m_id(0)
				, m_desc()
			{
			}
			SD3D9EffectPass(const core::stringc& _name, u32 _id)
				: m_name(_name)
				, m_id(_id)
				, m_desc()
			{
			}
			SD3D9EffectPass(const core::stringc& _name, u32 _id, const core::stringc& _script, bool _isSceneEffect)
				: m_name(_name)
				, m_id(_id)
				, m_desc(SD3D9EffectPassDescription(_script, _isSceneEffect))
			{
			}
			~SD3D9EffectPass()
			{
			}
			const bool isValid() const
			{
				return !m_name.empty();
			}
			const bool isName(const core::stringc& _name) const
			{
				return m_name.equals_ignore_case(_name);
			}
			u32										m_id;
			core::stringc							m_name;
			SD3D9EffectPassDescription				m_desc;
		};

	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_PASS_H_INCLUDED__