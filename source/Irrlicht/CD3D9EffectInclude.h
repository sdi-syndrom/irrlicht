// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

/**
 * TODO: split the extractEffectDetails in parts for a better update service
 */
#ifndef __C_D3D9_EFFECT_INCLUDE_H_INCLUDED__
#define __C_D3D9_EFFECT_INCLUDE_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_
#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include <d3dx9shader.h>
#include "irrArray.h"
#include "IFileSystem.h"

#ifndef _IRR_D3D_NO_SHADER_DEBUGGING
#include <stdio.h>
#endif

namespace irr
{
	namespace video
	{
		class CD3D9EffectInclude : public ID3DXInclude
		{
		public:
			CD3D9EffectInclude(irr::io::IFileSystem* fileSystem)
				: m_fileSystem(fileSystem)
			{
			}
			STDMETHOD(Open)(D3DXINCLUDE_TYPE IncludeType, LPCSTR pFileName, LPCVOID pParentData, LPCVOID* ppData, UINT* pBytes)
			{
				irr::io::path pFileNameStr = changeToDirIfNeccessary(pFileName);
				FILE* file = fopen(pFileNameStr.c_str(), "rb");
				if (!file)
					return E_FAIL;
				fseek(file, 0, SEEK_END);
				long size = ftell(file); fseek(file, 0, SEEK_SET);
				char* data = new char[size];
				fread(data, 1, size, file);
				fclose(file);
				*ppData = data;
				*pBytes = size;
				return S_OK;
			}
			STDMETHOD(Close)(LPCVOID pData)
			{
				if (pData)
					delete[] pData;
				m_fileSystem->changeWorkingDirectoryTo(m_pathes.getLast());
				m_pathes.erase(m_pathes.size() - 1);
				return S_OK;
			}

		private:
			irr::io::path changeToDirIfNeccessary(const irr::io::path& path)
			{
				m_pathes.push_back(m_fileSystem->getWorkingDirectory());
				irr::io::path dir = m_fileSystem->getFileDir(m_fileSystem->getAbsolutePath(path));
				m_fileSystem->changeWorkingDirectoryTo(dir);
				return m_fileSystem->getFileBasename(path);
			}
			irr::core::array<irr::io::path> m_pathes;
			irr::io::IFileSystem* m_fileSystem;
		};
	} // end namespace video
} // end namespace irr
#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __C_D3D9_EFFECT_INCLUDE_H_INCLUDED__
