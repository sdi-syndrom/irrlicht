// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#ifndef __C_D3D9_EFFECT_FORMAT_HELPER_H_INCLUDED__
#define __C_D3D9_EFFECT_FORMAT_HELPER_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include <d3d9types.h>
#include "irrString.h"
#include "irrMap.h"

namespace irr
{
	namespace video
	{
		class CD3D9EffectFormatHelper
		{
		public:
			CD3D9EffectFormatHelper()
			{
				insert("r8g8b8", D3DFMT_R8G8B8);
				insert("a8r8g8b8", D3DFMT_A8R8G8B8);
				insert("x8r8g8b8", D3DFMT_X8R8G8B8);
				insert("x1r5g5b5", D3DFMT_X1R5G5B5);
				insert("a1r5g5b5", D3DFMT_A1R5G5B5);
				insert("a4r4g4b4", D3DFMT_A4R4G4B4);
				insert("r3g3b2", D3DFMT_R3G3B2);
				insert("a8", D3DFMT_A8);
				insert("a8r3g3b2", D3DFMT_A8R3G3B2);
				insert("x4r4g4b4", D3DFMT_X4R4G4B4);
				insert("a2b10g10r10", D3DFMT_A2B10G10R10);
				insert("a8b8g8r8", D3DFMT_A8B8G8R8);
				insert("x8b8g8r8", D3DFMT_X8B8G8R8);
				insert("g16r16", D3DFMT_G16R16);
				insert("a2r10g10b10", D3DFMT_A2R10G10B10);
				insert("a16b16g16r16", D3DFMT_A16B16G16R16);
				insert("a8p8", D3DFMT_A8P8);
				insert("p8", D3DFMT_P8);
				insert("l8", D3DFMT_L8);
				insert("a8l8", D3DFMT_A8L8);
				insert("a4l4", D3DFMT_A4L4);
				insert("v8u8", D3DFMT_V8U8);
				insert("l6v5u5", D3DFMT_L6V5U5);
				insert("x8l8v8u8", D3DFMT_X8L8V8U8);
				insert("q8w8v8u8", D3DFMT_Q8W8V8U8);
				insert("v16u16", D3DFMT_V16U16);
				insert("a2w10v10u10", D3DFMT_A2W10V10U10);

				insert("uyvy", D3DFMT_UYVY);
				insert("r8g8_b8g8", D3DFMT_R8G8_B8G8);
				insert("yuy2", D3DFMT_YUY2);
				insert("g8r8_g8b8", D3DFMT_G8R8_G8B8);
				insert("dx1", D3DFMT_DXT1);
				insert("dx2", D3DFMT_DXT2);
				insert("dx3", D3DFMT_DXT3);
				insert("dx4", D3DFMT_DXT4);
				insert("dx5", D3DFMT_DXT5);

				insert("d16lockable", D3DFMT_D16_LOCKABLE);
				insert("d32", D3DFMT_D32);
				insert("d15s1", D3DFMT_D15S1);
				insert("d24s8", D3DFMT_D24S8);
				insert("d24x8", D3DFMT_D24X8);
				insert("d24x4s4", D3DFMT_D24X4S4);
				insert("d16", D3DFMT_D16);

				insert("d32flockable", D3DFMT_D32F_LOCKABLE);
				insert("d24fs8", D3DFMT_D24FS8);

				insert("l16", D3DFMT_L16);

				insert("vertexdata", D3DFMT_VERTEXDATA);
				insert("index16", D3DFMT_INDEX16);
				insert("index32", D3DFMT_INDEX32);

				insert("q16w16v16u16", D3DFMT_Q16W16V16U16);
				insert("multi2_argb8", D3DFMT_MULTI2_ARGB8);

				insert("r16f", D3DFMT_R16F);
				insert("g16r16f", D3DFMT_G16R16F);
				insert("a16b16g16r16f", D3DFMT_A16B16G16R16F);

				insert("r32f", D3DFMT_R32F);
				insert("g32r32f", D3DFMT_G32R32F);
				insert("a32b32g32r32f", D3DFMT_A32B32G32R32F);

				insert("cxv8u8", D3DFMT_CxV8U8);
			}
			~CD3D9EffectFormatHelper()
			{}

			const D3DFORMAT getFormatByName(const core::stringc& _name) const
			{
				core::map<core::stringc, D3DFORMAT>::Node *format_entry = m_formats.find(_name);
				if (format_entry)
					return format_entry->getValue();
				return D3DFMT_UNKNOWN;
			}
			const bool isDepthFormat(const core::stringc& _name) const
			{
				const D3DFORMAT val = getFormatByName(_name);
				return val >= D3DFMT_D16_LOCKABLE && val <= D3DFMT_D24FS8;
			}
		private:
			void insert(const core::stringc& _key, D3DFORMAT val)
			{
				m_formats.insert(_key, val);
			}
			core::map<core::stringc, D3DFORMAT> m_formats;
		};

	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __C_D3D9_EFFECT_FORMAT_HELPER_H_INCLUDED__