#ifndef __S_D3D9_EFFECT_TEXTURE_STATE_H_INCLUDED__
#define __S_D3D9_EFFECT_TEXTURE_STATE_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrString.h"

namespace irr
{
	namespace video
	{
		struct SD3D9EffectTextureState
		{
		public:
			SD3D9EffectTextureState()
				: m_hasTextureChanged(false)
				, m_textureName("")
			{
			}
			SD3D9EffectTextureState(bool _hasTextureChanged, const core::stringc& _textureName)
				: m_hasTextureChanged(_hasTextureChanged)
				, m_textureName(_textureName)
			{
			}
			SD3D9EffectTextureState(const SD3D9EffectTextureState& _other)
				: m_hasTextureChanged(_other.m_hasTextureChanged)
				, m_textureName(_other.m_textureName)
			{
			}
			~SD3D9EffectTextureState()
			{
			}
			SD3D9EffectTextureState& operator=(const SD3D9EffectTextureState& _other)
			{
				if (this != &_other) {
					m_hasTextureChanged = _other.m_hasTextureChanged;
					m_textureName = _other.m_textureName;
				}
				return *this;
			}
			bool hasChanged() const {
				return m_hasTextureChanged;
			}

			bool			m_hasTextureChanged;
			core::stringc	m_textureName;
		};
	}
}

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_TEXTURE_STATE_H_INCLUDED__