#ifndef __S_D3D9_EFFECT_BASE_DESCRIPTION_H_INCLUDED__
#define __S_D3D9_EFFECT_BASE_DESCRIPTION_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrString.h"
#include "irrArray.h"
#include "SD3D9EffectScriptLoop.h"

namespace irr
{
	namespace video
	{
		struct SD3D9EffectBaseDescription
		{
		public:
			SD3D9EffectBaseDescription();
			SD3D9EffectBaseDescription(const core::stringc& _scriptClass, const core::stringc& _scriptOrder, const core::stringc& _scriptOutput);
			SD3D9EffectBaseDescription(const core::stringc& _scriptClass, const core::stringc& _scriptOrder, const core::stringc& _scriptOutput, const core::stringc& _script);
			SD3D9EffectBaseDescription(const core::stringc& _scriptClass, const core::stringc& _scriptOrder, const core::stringc& _scriptOutput, const core::stringc& _script, bool _isSceneEffect);
			SD3D9EffectBaseDescription(const core::stringc& _script, bool _isSceneEffect);
			SD3D9EffectBaseDescription(const SD3D9EffectBaseDescription& _other);

			SD3D9EffectBaseDescription& operator=(const SD3D9EffectBaseDescription& _other);
			~SD3D9EffectBaseDescription();

			void reset();

			void checkScript(const core::stringc& _stringToParse);

			const ETP_Desc getType() const
			{
				return ETPD_DUMMY;
			}

			const bool isValidScript() const
			{
				return !m_scrLoop.empty();
			}

			const bool isSceneEffect() const
			{
				return m_isSceneEffect;
			}

			const bool isValueIn(const core::stringc& _expectedVal, const core::stringc& _valToCheck) const
			{
				return _valToCheck.find(_expectedVal.c_str()) > -1;
			}

			core::stringc						 m_ScriptClass;
			core::stringc						 m_ScriptOrder;
			core::stringc						 m_ScriptOutput;

			E_PassDrawType						 m_drawType;

			core::array<SD3D9EffectScriptLoop>	 m_scrLoop;

			bool								 m_isSceneEffect;

		protected:
			core::array<core::stringc> parseTechnique(const core::stringc& script) {
				core::array<core::stringc> result;
				const s32 pQS = script.findFirst('?');
				s32 pos = pQS > -1 ? pQS : script.findFirst('=');
				if (pos != -1) {
					pos += 1;
					s32 lastSign = script.findFirst(';');
					lastSign = lastSign > -1 ? lastSign : script.size();
					core::stringc optionsStr = script.subString(pos, lastSign - pos);
					result = parseKeyValuePairs(optionsStr, ":");
				}
				return result;
			}
		private:
			core::array<core::stringc> parseKeyValuePairs(core::stringc _toParse, const core::stringc& _sep) {
				core::array<core::stringc> result;
				s32 pos = 0;
				const s32 sepLen = _sep.size();
				while ((pos = _toParse.find(_sep.c_str())) > -1) //or 0?
				{
					result.push_back(_toParse.subString(0, pos));
					_toParse = _toParse.subString(pos + sepLen, _toParse.size() - pos - sepLen);
				}
				if (!_toParse.empty())
					result.push_back(_toParse);
				return result;
			}
			//!A helper to determine 
			core::array<core::stringc> getValues(const core::stringc& _stringToParse, const core::stringc& _search)
			{
				core::array<core::stringc> result;
				core::array<core::stringc> nameVal = parseKeyValuePairs(_stringToParse, ";");
				for (u32 idx = 0; idx < nameVal.size(); ++idx) {
					const s32 pos = nameVal[idx].find("=");
					if (pos > 0) {
						core::stringc name = nameVal[idx].subString(0, pos);

						//okay here lacks a check of multiple names like name0, name1 and so on
						if (name.find(_search.c_str()) > -1) {
							if (u32(pos + 1) < nameVal[idx].size()) {
								core::stringc tmpName = nameVal[idx].subString(pos + 1, nameVal[idx].size());
								tmpName.trim();
								if (tmpName.size() > 0)
									result.push_back(tmpName);
							}
						}
					}
				}
				return result;
			}

			struct SEffectScriptKeyValue
			{
				SEffectScriptKeyValue()
					: m_name("")
					, m_value("")
				{
				}

				SEffectScriptKeyValue(const core::stringc& _name, const core::stringc& _value)
					: m_name(_name)
					, m_value(_value)
				{
					m_name.make_lower();
				}

				SEffectScriptKeyValue(const core::array<core::stringc>& _nameValue)
					: m_name(_nameValue.size() > 0 ? _nameValue[0] : "")
					, m_value(_nameValue.size() > 1 ? _nameValue[1] : "")
				{
					m_name.make_lower();
				}

				SEffectScriptKeyValue(const SEffectScriptKeyValue& _other)
					: m_name(_other.m_name)
					, m_value(_other.m_value)
				{
				}

				~SEffectScriptKeyValue()
				{
				}

				SEffectScriptKeyValue& operator=(const SEffectScriptKeyValue& _other)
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

		};
	}
}

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_BASE_DESCRIPTION_H_INCLUDED__
