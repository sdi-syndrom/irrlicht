#ifndef __S_EFFECT_SCRIPT_VALUE_H_INCLUDED__
#define __S_EFFECT_SCRIPT_VALUE_H_INCLUDED__

#include "IrrCompileConfig.h"

#include "irrString.h"
#include "irrArray.h"

namespace irr
{
	namespace video
	{
		struct SEffectScriptValue
		{
			SEffectScriptValue()
				: m_name("")
				, m_value("")
			{}

			SEffectScriptValue(const core::stringc& _name, const core::stringc& _value)
				: m_name(_name)
				, m_value(_value)
			{
				m_name.make_lower();
			}

			SEffectScriptValue(const core::array<core::stringc>& _nameValue)
				: m_name(_nameValue.size() > 0 ? _nameValue[0] : "")
				, m_value(_nameValue.size() > 1 ? _nameValue[1] : "")
			{
				m_name.make_lower();
			}

			SEffectScriptValue(const SEffectScriptValue& _other)
				: m_name(_other.m_name)
				, m_value(_other.m_value)
			{}

			~SEffectScriptValue()
			{}

			SEffectScriptValue& operator=(const SEffectScriptValue& _other)
			{
				if (this != &_other) {
					m_name = _other.m_name;
					m_value = _other.m_value;
				}
				return *this;
			}

			const bool isValidName() const
			{
				return !m_name.empty();
			}

			const bool isName(const core::stringc& _expectedVal) const
			{
				return m_name.find(_expectedVal.c_str()) > -1;
			}

			const bool isValue(const core::stringc& _expectedVal) const
			{
				return m_value.equals_ignore_case(_expectedVal);
			}

			core::stringc m_name;
			core::stringc m_value;
		};
	}
}

#endif // __S_EFFECT_SCRIPT_VALUE_H_INCLUDED__
