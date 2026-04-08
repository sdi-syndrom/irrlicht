#ifndef __S_EFFECT_SCRIPT_TEXTURE_H_INCLUDED__
#define __S_EFFECT_SCRIPT_TEXTURE_H_INCLUDED__

#include "IrrCompileConfig.h"

#include "irrString.h"

namespace irr
{
	namespace video
	{
		struct SEffectScriptTexture
		{
			SEffectScriptTexture()
				: IsTextureUsed(false)
				, TextureName("")
			{}

			SEffectScriptTexture(bool _isTextureUsed, const core::stringc& _textureName)
				: IsTextureUsed(_isTextureUsed)
				, TextureName(_textureName)
			{}

			SEffectScriptTexture(const SEffectScriptTexture& _other)
				: IsTextureUsed(_other.IsTextureUsed)
				, TextureName(_other.TextureName)
			{}

			~SEffectScriptTexture()
			{}

			SEffectScriptTexture& operator=(const SEffectScriptTexture& _other)
			{
				if (this != &_other) {
					IsTextureUsed = _other.IsTextureUsed;
					TextureName = _other.TextureName;
				}
				return *this;
			}

			bool operator==(const SEffectScriptTexture& _other) const
			{
				return (IsTextureUsed == _other.IsTextureUsed 
					 && TextureName == _other.TextureName);
			}

			bool			IsTextureUsed;
			core::stringc	TextureName;
		};
	}
}
#endif // __S_EFFECT_SCRIPT_TEXTURE_H_INCLUDED__
