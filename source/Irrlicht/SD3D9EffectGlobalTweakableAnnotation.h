#ifndef __S_D3D9_EFFECT_GLOBAL_TWEAKABLE_ANNOTATION_H_INCLUDED__
#define __S_D3D9_EFFECT_GLOBAL_TWEAKABLE_ANNOTATION_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrString.h"

namespace irr
{
	namespace video
	{
		struct SD3D9EffectGlobalTweakableAnnotation
		{
		public:
			SD3D9EffectGlobalTweakableAnnotation(const core::stringc& _name, const core::stringc& _param)
				: m_name(_name), m_value(_param), m_valueToCompare(_param)
			{
				m_name.make_lower();
				m_valueToCompare.make_lower();
			}
			SD3D9EffectGlobalTweakableAnnotation(const SD3D9EffectGlobalTweakableAnnotation& _other)
				: m_name(_other.m_name), m_value(_other.m_value), m_valueToCompare(_other.m_valueToCompare)
			{}
			virtual ~SD3D9EffectGlobalTweakableAnnotation()
			{}
			SD3D9EffectGlobalTweakableAnnotation& operator=(const SD3D9EffectGlobalTweakableAnnotation& _other)
			{
				if (this != &_other)
				{
					m_name = _other.m_name;
					m_value = _other.m_value;
					m_valueToCompare = _other.m_valueToCompare;
				}
				return *this;
			}

			const bool isName(const core::stringc& _name) const
			{
				return _name == m_name;
			}
			const bool isInValue(core::stringc _val) const
			{
				_val.make_lower();
				return m_valueToCompare.find(_val.c_str()) != -1;
			}
			void setValue(const core::stringc& _val)
			{
				m_value = _val;
				m_valueToCompare = _val;
				m_valueToCompare.make_lower();
			}
			core::stringc m_name;
			core::stringc m_value;
			core::stringc m_valueToCompare;
		};
	} //end namespace video
} //end namespace irr
#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif //__S_D3D9_EFFECT_GLOBAL_TWEAKABLE_ANNOTATION_H_INCLUDED__