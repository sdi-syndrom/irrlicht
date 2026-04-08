#include "SD3D9EffectDescription.h"

namespace irr
{
	namespace video
	{

		SD3D9EffectDescription::SD3D9EffectDescription()
			: m_currentTechniqueName("")
			, m_currentTechniqueIndex(0)
			, SD3D9EffectBaseDescription()
		{
		}
		SD3D9EffectDescription::SD3D9EffectDescription(const core::stringc& _scriptClass,
			const core::stringc& _scriptOrder,
			const core::stringc& _scriptOutput,
			const core::stringc& _script)
			: m_currentTechniqueName("")
			, m_currentTechniqueIndex(0)
			, SD3D9EffectBaseDescription(_scriptClass, _scriptOrder, _scriptOutput)
		{
			checkScript(_script);
		}
		SD3D9EffectDescription::SD3D9EffectDescription(const SD3D9EffectDescription& _other)
			: SD3D9EffectBaseDescription(_other)
		{
			m_currentTechniqueName = _other.m_currentTechniqueName;
			m_currentTechniqueIndex = _other.m_currentTechniqueIndex;
		}
		SD3D9EffectDescription::~SD3D9EffectDescription()
		{
		}
		SD3D9EffectDescription& SD3D9EffectDescription::operator=(const SD3D9EffectDescription& _other)
		{
			if (this != &_other) {
				m_ScriptClass = _other.m_ScriptClass;
				m_ScriptOrder = _other.m_ScriptOrder;
				m_ScriptOutput = _other.m_ScriptOutput;
				m_drawType = _other.m_drawType;
				m_scrLoop = _other.m_scrLoop;
				m_isSceneEffect = _other.m_isSceneEffect;
				m_currentTechniqueName = _other.m_currentTechniqueName;
				m_currentTechniqueIndex = _other.m_currentTechniqueIndex;
			}
			return *this;
		}

		void SD3D9EffectDescription::checkScript(const core::stringc& _stringToParse)
		{
			m_allTechiqueNames = parseTechnique(_stringToParse);
			if (!m_allTechiqueNames.empty() && m_allTechiqueNames[0].size() > 0)
			{
				//bug fixing
				m_currentTechniqueName = m_allTechiqueNames[0];
			}
		}

		EffectPassType SD3D9EffectDescription::getEffectPassType()
		{
			EffectPassType type = EPT_DUMMY;

			if (m_ScriptClass.equals_ignore_case("scene")) {
				if (m_ScriptOrder.equals_ignore_case("postprocess"))
				{
					type = EPT_POSTSCENE;
				}
				else if (m_ScriptOrder.equals_ignore_case("preprocess"))
				{
					type = EPT_PRESCENE;
				}
				else
				{
					type = EPT_STANDARDSCENE;
				}
			}
			else if (m_ScriptClass.equals_ignore_case("sceneorobject")) {
				if (m_ScriptOrder.equals_ignore_case("postprocess"))
				{
					type = EPT_POSTSCENEOROBJECT;
				}
				else if (m_ScriptOrder.equals_ignore_case("preprocess"))
				{
					type = EPT_PRESCENEOROBJECT;
				}
				else
				{
					type = EPT_SCENEOROBJECT;
				}
			}
			else {
				type = EPT_OBJECT;
			}
			return type;
		}

	}
}