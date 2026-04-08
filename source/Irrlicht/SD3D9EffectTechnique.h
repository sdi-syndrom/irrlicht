#ifndef __S_D3D9_EFFECT_TECHNIQUE_H_INCLUDED__
#define __S_D3D9_EFFECT_TECHNIQUE_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrArray.h"
#include "irrString.h"

#include "SD3D9EffectTechniqueDescription.h"
#include "SD3D9EffectPass.h"

namespace irr
{
	namespace video
	{
		struct SD3D9EffectTechnique
		{
		public:
			SD3D9EffectTechnique()
				: m_techniqueName("")
				, m_techniqueDesc()
				, m_pass()
			{
			}
			SD3D9EffectTechnique(const core::stringc& _name)
				: m_techniqueName(_name)
				, m_techniqueDesc()
				, m_pass()
			{
			}
			SD3D9EffectTechnique(const core::stringc& _name,
				const core::stringc& _scriptClass,
				const core::stringc& _scriptOrder,
				const core::stringc& _scriptOutput,
				const core::stringc& _script)
				: m_techniqueName(_name)
				, m_techniqueDesc(SD3D9EffectTechniqueDescription(_scriptClass, _scriptOrder, _scriptOutput, _script))
				, m_pass()
			{
			}

			SD3D9EffectTechnique(const SD3D9EffectTechnique& _other)
				: m_techniqueName(_other.m_techniqueName)
				, m_techniqueDesc(_other.m_techniqueDesc)
				, m_pass(_other.m_pass)
			{
			}
			~SD3D9EffectTechnique()
			{
			}

			const bool isValid() const
			{
				return !m_techniqueName.empty();
			}
			const bool isName(const core::stringc& _name) const
			{
				return m_techniqueName.equals_ignore_case(_name);
			}

			void updateTechniqueDescription(s32 id)
			{
				m_techniqueDesc.setPassIDsByName(m_pass[id].m_name, m_pass[id].m_id, id);
			}
			u32 addPass(const core::stringc& _name, u32 _id, const core::stringc& _script, bool _isSceneEffect)
			{
				m_pass.push_back(SD3D9EffectPass(_name, _id, _script, _isSceneEffect));
				updateTechniqueDescription(m_pass.size() - 1);
				return m_pass.size() - 1;
			}

			u32 addPass(const core::stringc& _name, u32 _id)
			{
				m_pass.push_back(SD3D9EffectPass(_name, _id));
				return m_pass.size() - 1;
			}

			SD3D9EffectPass* getPass(const core::stringc& _name)
			{
				for (u32 idx = 0; idx < m_pass.size(); ++idx)
				{
					if (m_pass[idx].isName(_name))
						return &m_pass[idx];
				}
				return NULL;
			}

			core::stringc									m_techniqueName;
			SD3D9EffectTechniqueDescription					m_techniqueDesc;
			core::array<SD3D9EffectPass>					m_pass;
		};

	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_TECHNIQUE_H_INCLUDED__
