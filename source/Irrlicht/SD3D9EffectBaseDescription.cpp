#include "SD3D9EffectBaseDescription.h"


namespace irr
{
	namespace video
	{
		SD3D9EffectBaseDescription::SD3D9EffectBaseDescription()
			: m_ScriptClass("")
			, m_ScriptOrder("")
			, m_ScriptOutput("")
			, m_drawType(EFDT_DUMMY)
			, m_scrLoop()
			, m_isSceneEffect(false)
		{
		}
		SD3D9EffectBaseDescription::SD3D9EffectBaseDescription(const core::stringc& _scriptClass, const core::stringc& _scriptOrder, const core::stringc& _scriptOutput)
			: m_ScriptClass(_scriptClass)
			, m_ScriptOrder(_scriptOrder)
			, m_ScriptOutput(_scriptOutput)
			, m_drawType(EFDT_DUMMY)
			, m_scrLoop()
			, m_isSceneEffect(false)
		{
		}
		SD3D9EffectBaseDescription::SD3D9EffectBaseDescription(const core::stringc& _scriptClass, const core::stringc& _scriptOrder, const core::stringc& _scriptOutput, const core::stringc& _script)
			: m_ScriptClass(_scriptClass)
			, m_ScriptOrder(_scriptOrder)
			, m_ScriptOutput(_scriptOutput)
			, m_drawType(EFDT_DUMMY)
			, m_scrLoop()
			, m_isSceneEffect(false)
		{
			checkScript(_script);
		}
		SD3D9EffectBaseDescription::SD3D9EffectBaseDescription(const core::stringc& _scriptClass, const core::stringc& _scriptOrder, const core::stringc& _scriptOutput, const core::stringc& _script, bool _isSceneEffect)
			: m_ScriptClass(_scriptClass)
			, m_ScriptOrder(_scriptOrder)
			, m_ScriptOutput(_scriptOutput)
			, m_drawType(EFDT_DUMMY)
			, m_scrLoop()
			, m_isSceneEffect(_isSceneEffect)
		{
			checkScript(_script);
		}
		SD3D9EffectBaseDescription::SD3D9EffectBaseDescription(const core::stringc& _script, bool _isSceneEffect)
			: m_ScriptClass("")
			, m_ScriptOrder("")
			, m_ScriptOutput("")
			, m_drawType(EFDT_DUMMY)
			, m_scrLoop()
			, m_isSceneEffect(_isSceneEffect)
		{
			checkScript(_script);
		}
		SD3D9EffectBaseDescription::SD3D9EffectBaseDescription(const SD3D9EffectBaseDescription& _other)
			: m_ScriptClass(_other.m_ScriptClass)
			, m_ScriptOrder(_other.m_ScriptOrder)
			, m_ScriptOutput(_other.m_ScriptOutput)
			, m_drawType(_other.m_drawType)
			, m_scrLoop(_other.m_scrLoop)
			, m_isSceneEffect(_other.m_isSceneEffect)
		{
		}
		SD3D9EffectBaseDescription& SD3D9EffectBaseDescription::operator=(const SD3D9EffectBaseDescription& _other)
		{
			if (this != &_other) {
				m_ScriptClass = _other.m_ScriptClass;
				m_ScriptOrder = _other.m_ScriptOrder;
				m_ScriptOutput = _other.m_ScriptOutput;
				m_drawType = _other.m_drawType;
				m_scrLoop = _other.m_scrLoop;
				m_isSceneEffect = _other.m_isSceneEffect;
			}
			return *this;
		}
		SD3D9EffectBaseDescription::~SD3D9EffectBaseDescription()
		{
		}

		void SD3D9EffectBaseDescription::reset()
		{
			*this = SD3D9EffectBaseDescription();
		}


		void SD3D9EffectBaseDescription::checkScript(const core::stringc& _stringToParse)
		{
			core::array<core::stringc> nameVal = parseKeyValuePairs(_stringToParse, ";");

			core::stringc cid;
			core::stringc did;
			s32 lbegin = -1;
			bool isPass = true;
			for (u32 idx = 0; idx < nameVal.size(); ++idx)
			{
				SD3D9EffectScriptLoop l;
				SEffectScriptKeyValue effectScriptValue(parseKeyValuePairs(nameVal[idx], "="));

				if (!effectScriptValue.isValidName())
					continue;

				if (effectScriptValue.isName("draw"))
				{
					if (effectScriptValue.isValue("buffer"))
					{
						m_drawType = EFDT_BUFFER;
					}
					else if (effectScriptValue.isValue("geometry"))
					{
						m_drawType = EFDT_GEOMETRY;
					}
					else if (effectScriptValue.isValue("scene"))
					{
						m_drawType = EFDT_SCENE;
					}
					l.m_drawType = m_drawType;
					m_scrLoop.push_back(l);
				}
				else if (effectScriptValue.isName("rendercolortarget"))
				{
					l.m_colorRenderTargetTexture.m_hasTextureChanged = true;
					l.m_colorRenderTargetTexture.m_textureName = effectScriptValue.m_value;
					m_scrLoop.push_back(l);
				}
				else if (effectScriptValue.isName("renderdepthstenciltarget"))
				{
					l.m_depthRenderTargetTexture.m_hasTextureChanged = true;
					l.m_depthRenderTargetTexture.m_textureName = effectScriptValue.m_value;
					m_scrLoop.push_back(l);
				}
				else if (effectScriptValue.isName("scriptexternal"))
				{
					if (effectScriptValue.isValue("color"))
					{
						l.m_isExternalColor = true;
					}
					m_scrLoop.push_back(l);
				}
				else if (effectScriptValue.isName("clearsetcolor"))
				{
					cid = effectScriptValue.m_value;
				}
				else if (effectScriptValue.isName("clearsetdepth"))
				{
					did = effectScriptValue.m_value;
				}
				else if (effectScriptValue.isName("clear"))
				{
					if (effectScriptValue.isValue("color"))
					{
						l.m_clearColorID = cid;
						m_scrLoop.push_back(l);
					}
					else if (effectScriptValue.isValue("depth"))
					{
						l.m_clearDepthID = did;
						m_scrLoop.push_back(l);
					}
				}
				else if (effectScriptValue.isName("loopgetindex"))
				{
					l.m_loopIdxID = effectScriptValue.m_value;
					m_scrLoop.push_back(l);
					lbegin = m_scrLoop.size() - 1;
				}
				else if (effectScriptValue.isName("loopbycount"))
				{
					l.m_loopCntID = effectScriptValue.m_value;
					m_scrLoop.push_back(l);
					lbegin = m_scrLoop.size() - 1;
				}
				else if (effectScriptValue.isName("loopend"))
				{
					l.m_loopBegin = lbegin;
					m_scrLoop.push_back(l);
				}
				else if (effectScriptValue.isName("pass"))
				{
					isPass = false;
					l.m_techniquePass = SD3D9EffectTechniquePass(effectScriptValue.m_value);
					m_scrLoop.push_back(l);
				}
				else if (effectScriptValue.isName("renderport"))
				{
					l.m_isRenderPort = true;
					l.m_renderPortID = effectScriptValue.m_value;
					m_scrLoop.push_back(l);
				}
			}
			if (isPass && ((m_scrLoop.size() > 0 && /*m_scrLoop[m_scrLoop.size() - 1].*/m_drawType == EFDT_DUMMY) || m_scrLoop.size() <= 0))
			{
				SD3D9EffectScriptLoop l;
				l.m_drawType = EFDT_GEOMETRY;
				m_scrLoop.push_back(l);
			}
		}

	} // end namespace video
} // end namespace irr