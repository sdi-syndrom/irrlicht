#ifndef __S_D3D9_EFFECT_TEXTURE_TO_NAME_H_INCLUDED__
#define __S_D3D9_EFFECT_TEXTURE_TO_NAME_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include "irrArray.h"
#include "irrString.h"
#include "ITexture.h"
#include <d3d9types.h>

namespace irr
{
	namespace video
	{
		//! Texture class
		struct SD3D9TextureToName
		{
		public:
			enum TextureType
			{
				NONE,
				DIRECT3D_TEXTURE,	// IDirect3DTexture9
				IRRLICHT_TEXTURE, 	// ITexture
				DIRECT3D_SURFACE, // IDirect3DSurface9
			};

			SD3D9TextureToName()
				: m_name("")
				, m_type(NONE)
			{
			}
			SD3D9TextureToName(const core::stringc& _name, IDirect3DBaseTexture9* _texture)
				: m_name(_name)
				, m_texture(_texture)
				, m_type(DIRECT3D_TEXTURE)
			{
			}
			SD3D9TextureToName(const core::stringc& _name, IDirect3DSurface9* _surface)
				: m_name(_name)
				, m_surface(_surface)
				, m_type(DIRECT3D_SURFACE)
			{
			}
			SD3D9TextureToName(const core::stringc& _name, ITexture* _texture)
				: m_name(_name)
				, m_targetTexture(_texture)
				, m_type(IRRLICHT_TEXTURE)
			{
			}
			SD3D9TextureToName(const SD3D9TextureToName& _other)
				: m_name(_other.m_name)
				, m_type(_other.m_type)
			{
				switch (m_type)
				{
				case DIRECT3D_TEXTURE:
					m_texture = _other.m_texture;
					break;
				case DIRECT3D_SURFACE:
					m_surface = _other.m_surface;
					break;
				case IRRLICHT_TEXTURE:
					m_targetTexture = _other.m_targetTexture;
					break;
				case NONE:
				default:
					break;
				}
			}
			~SD3D9TextureToName()
			{
			}
			SD3D9TextureToName& operator=(const SD3D9TextureToName& _other)
			{
				if (this != &_other)
				{
					m_name = _other.m_name;
					m_type = _other.m_type;
					switch (m_type)
					{
					case DIRECT3D_TEXTURE:
						m_texture = _other.m_texture;
						break;
					case DIRECT3D_SURFACE:
						m_surface = _other.m_surface;
						break;
					case IRRLICHT_TEXTURE:
						m_targetTexture = _other.m_targetTexture;
						break;
					case NONE:
					default:
						break;
					}
				}
				return *this;
			}
			void drop()
			{
				switch (m_type)
				{
				case DIRECT3D_TEXTURE:
					if (m_texture)
						m_texture->Release();
					break;
				case DIRECT3D_SURFACE:
					if (m_surface)
						m_surface->Release();
					break;
				case IRRLICHT_TEXTURE:
					if (m_targetTexture)
						m_targetTexture->drop();
					break;
				case NONE:
				default:
					break;
				}
			}
			TextureType getType() const
			{
				return m_type;
			}
			const core::stringc& getName() const
			{
				return m_name;
			}
			IDirect3DBaseTexture9* getTexture() const
			{
				return m_texture;
			}
			IDirect3DSurface9* getSurface() const
			{
				return m_surface;
			}
			ITexture* getTargetTexture() const
			{
				return m_targetTexture;
			}
			const bool isName(const core::stringc& _name) const
			{
				return m_name.equals_ignore_case(_name);
			}
			const bool isType(TextureType _type) const
			{
				return _type == m_type;
			}
			const bool isNameAndType(const core::stringc& _name, TextureType _type) const
			{
				return isType(_type) && isName(_name);
			}

			core::stringc m_name;
			TextureType m_type;
			union
			{
				IDirect3DBaseTexture9* m_texture;
				ITexture* m_targetTexture;
				IDirect3DSurface9* m_surface;
			};

		};


	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_TEXTURE_TO_NAME_H_INCLUDED__