// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#ifndef __C_D3D9_EFFECT_CORE_HELPER_H_INCLUDED__
#define __C_D3D9_EFFECT_CORE_HELPER_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include <d3dx9shader.h>
#include <d3dx9tex.h>
#include "os.h"

//if we use the new DX9 under vista the default compiler for shaders are DX10
#define SHADER_BACKWARDS_COMPATIBILITY

//uncomment the following line to show some console output for effect file handling
//#define __SPECIAL_EFFECT_DBG_OUT

namespace irr
{
	namespace video
	{
		class CD3D9EffectCore
		{
		public:
			static FARPROC getProcAdressOfDXFunction(const core::stringc& _name)
			{
				static HMODULE hMod = 0;
				FARPROC fnt;
				core::stringc strDllName = "d3dx9_";
				if ((int)D3DX_SDK_VERSION == 33)
					strDllName += 32;
				else
					strDllName += (int)D3DX_SDK_VERSION;
				strDllName += ".dll";

				if (!hMod)
				{
					// try to load dll
					hMod = LoadLibrary(strDllName.c_str());
				}

				if (hMod)
				{
					fnt = GetProcAddress(hMod, _name.c_str());
					if (!fnt)
					{
						core::stringc desc;
						desc = "Could not load function ";
						desc += _name;
						desc += " from dll.";
						os::Printer::log(desc.c_str(), strDllName.c_str(), ELL_ERROR);
						return 0;
					}
					return fnt;
				}
				else
				{
					os::Printer::log("Could not load the specified directx dll!", strDllName.c_str(), ELL_ERROR);
					return 0;
				}
			}

			static HRESULT stubD3DXCreateEffectFromFile(IDirect3DDevice9* dev, LPCSTR pSrcFile, CONST D3DXMACRO* pDefines,
				LPD3DXINCLUDE pInclude, DWORD Flags, LPD3DXEFFECTPOOL pPool, LPD3DXEFFECT* ppEffect,
				LPD3DXBUFFER* ppCompilationErrors)
			{

#if ( D3DX_SDK_VERSION < 24 ) 
				// directly link functions, old d3d sdks didn't try to load external dlls
				// when linking to the d3dx9.lib
#pragma comment (lib, "d3dx9.lib")
#pragma comment (lib, "d3d9.lib")

				return D3DXCreateEffectFromFile(dev, pSrcFile, pDefines, pInclude, Flags, pPool, ppEffect, ppCompilationErrors);
#else
				{
					// try to load shader functions from the dll and print error if failed.

					typedef HRESULT(WINAPI* D3DXCreateEffectFromFileFunction)(IDirect3DDevice9* dev, LPCSTR pSrcFile,
						CONST D3DXMACRO* pDefines, LPD3DXINCLUDE pInclude, DWORD Flags, LPD3DXEFFECTPOOL pPool, LPD3DXEFFECT* ppEffect,
						LPD3DXBUFFER* ppCompilationErrors);

					static bool LoadFailed = false;
					static D3DXCreateEffectFromFileFunction pFn = 0;

					if (!pFn && !LoadFailed)
					{
						pFn = (D3DXCreateEffectFromFileFunction)getProcAdressOfDXFunction("D3DXCreateEffectFromFileA");
						if (!pFn)
						{
							LoadFailed = true;
							os::Printer::log("Could not load effect function D3DXCreateEffectFromFileA from dll, effect disabled", ELL_ERROR);
						}
					}

					if (pFn)
					{
#ifdef SHADER_BACKWARDS_COMPATIBILITY
						Flags |= D3DXSHADER_ENABLE_BACKWARDS_COMPATIBILITY;
#endif
						// call already loaded function
						return (*pFn)(dev, pSrcFile, pDefines, pInclude, Flags, pPool, ppEffect, ppCompilationErrors);
					}
				}
#endif // D3DX_SDK_VERSION < 24

				return 0;
			}

			static HRESULT stubD3DXCreateEffectCompilerFromFile(LPCSTR pSrcFile, CONST D3DXMACRO* pDefines,
				LPD3DXINCLUDE pInclude, DWORD Flags, LPD3DXEFFECTCOMPILER* ppEffectCompiler,
				LPD3DXBUFFER* ppParseErrors)
			{

#if ( D3DX_SDK_VERSION < 24 ) 
				// directly link functions, old d3d sdks didn't try to load external dlls
				// when linking to the d3dx9.lib
#pragma comment (lib, "d3dx9.lib")
#pragma comment (lib, "d3d9.lib")

				return D3DXCreateEffectCompilerFromFile(pSrcFile, pDefines, pInclude, Flags, ppEffectCompiler, ppParseErrors);
#else
				{
					// try to load shader functions from the dll and print error if failed.

					typedef HRESULT(WINAPI* D3DXCreateEffectCompilerFromFileFunction)(LPCSTR pSrcFile,
						CONST D3DXMACRO* pDefines, LPD3DXINCLUDE pInclude, DWORD Flags, LPD3DXEFFECTCOMPILER* ppEffectCompiler,
						LPD3DXBUFFER* ppParseErrors);

					static bool LoadFailed = false;
					static D3DXCreateEffectCompilerFromFileFunction pFn = 0;

					if (!pFn && !LoadFailed)
					{
						pFn = (D3DXCreateEffectCompilerFromFileFunction)getProcAdressOfDXFunction("D3DXCreateEffectCompilerFromFileA");
						if (!pFn)
						{
							LoadFailed = true;
							os::Printer::log("Could not load effect function D3DXCreateEffectCompilerFromFileA from dll, compiler disabled", ELL_ERROR);
						}
					}

					if (pFn)
					{
#ifdef SHADER_BACKWARDS_COMPATIBILITY
						Flags |= D3DXSHADER_ENABLE_BACKWARDS_COMPATIBILITY;
#endif
						// call already loaded function
						return (*pFn)(pSrcFile, pDefines, pInclude, Flags, ppEffectCompiler, ppParseErrors);
					}
				}
#endif // D3DX_SDK_VERSION < 24

				return 0;
			}
			static HRESULT stubD3DXCreateTextureShader(CONST DWORD* pFunction, LPD3DXTEXTURESHADER* ppTextureShader)
			{

#if ( D3DX_SDK_VERSION < 24 ) 
				// directly link functions, old d3d sdks didn't try to load external dlls
				// when linking to the d3dx9.lib
#pragma comment (lib, "d3dx9.lib")
#pragma comment (lib, "d3d9.lib")

				return D3DXCreateTextureShader(pFunction, ppTextureShader);
#else
				{
					// try to load shader functions from the dll and print error if failed.

					typedef HRESULT(WINAPI* D3DXCreateTextureShaderFunction)(CONST DWORD* pFunction, LPD3DXTEXTURESHADER* ppTextureShader);

					static bool LoadFailed = false;
					static D3DXCreateTextureShaderFunction pFn = 0;

					if (!pFn && !LoadFailed)
					{
						pFn = (D3DXCreateTextureShaderFunction)getProcAdressOfDXFunction("D3DXCreateTextureShader");
						if (!pFn)
						{
							LoadFailed = true;
							os::Printer::log("Could not load effect function D3DXCreateTextureShader from dll, function disabled", ELL_ERROR);
						}
					}

					if (pFn)
					{
						// call already loaded function
						return (*pFn)(pFunction, ppTextureShader);
					}
				}
#endif // D3DX_SDK_VERSION < 24

				return 0;
			}
			static HRESULT stubD3DXFillVolumeTextureTX(LPDIRECT3DVOLUMETEXTURE9 pTexture, LPD3DXTEXTURESHADER pTextureShader)
			{

#if ( D3DX_SDK_VERSION < 24 ) 
				// directly link functions, old d3d sdks didn't try to load external dlls
				// when linking to the d3dx9.lib
#pragma comment (lib, "d3dx9.lib")
#pragma comment (lib, "d3d9.lib")

				return D3DXFillVolumeTextureTX(pTexture, pTextureShader);
#else
				{
					// try to load shader functions from the dll and print error if failed.

					typedef HRESULT(WINAPI* D3DXFillVolumeTextureTXFunction)(LPDIRECT3DVOLUMETEXTURE9 pTexture, LPD3DXTEXTURESHADER pTextureShader);

					static bool LoadFailed = false;
					static D3DXFillVolumeTextureTXFunction pFn = 0;

					if (!pFn && !LoadFailed)
					{
						pFn = (D3DXFillVolumeTextureTXFunction)getProcAdressOfDXFunction("D3DXFillVolumeTextureTX");

						if (!pFn)
						{
							LoadFailed = true;
							os::Printer::log("Could not load effect function D3DXFillVolumeTextureTX from dll, function disabled", ELL_ERROR);
						}
					}

					if (pFn)
					{
						// call already loaded function
						return (*pFn)(pTexture, pTextureShader);
					}
				}
#endif // D3DX_SDK_VERSION < 24

				return 0;
			}
			static HRESULT stubD3DXFillCubeTextureTX(LPDIRECT3DCUBETEXTURE9 pTexture, LPD3DXTEXTURESHADER pTextureShader)
			{

#if ( D3DX_SDK_VERSION < 24 ) 
				// directly link functions, old d3d sdks didn't try to load external dlls
				// when linking to the d3dx9.lib
#pragma comment (lib, "d3dx9.lib")
#pragma comment (lib, "d3d9.lib")

				return D3DXFillCubeTextureTX(pTexture, pTextureShader);
#else
				{
					// try to load shader functions from the dll and print error if failed.

					typedef HRESULT(WINAPI* D3DXFillCubeTextureTXFunction)(LPDIRECT3DCUBETEXTURE9 pTexture, LPD3DXTEXTURESHADER pTextureShader);

					static bool LoadFailed = false;
					static D3DXFillCubeTextureTXFunction pFn = 0;

					if (!pFn && !LoadFailed)
					{
						pFn = (D3DXFillCubeTextureTXFunction)getProcAdressOfDXFunction("D3DXFillCubeTextureTX");

						if (!pFn)
						{
							LoadFailed = true;
							os::Printer::log("Could not load effect function D3DXFillCubeTextureTX from dll, function disabled", ELL_ERROR);
						}
					}

					if (pFn)
					{
						// call already loaded function
						return (*pFn)(pTexture, pTextureShader);
					}
				}
#endif // D3DX_SDK_VERSION < 24

				return 0;
			}
			static HRESULT stubD3DXFillTextureTX(LPDIRECT3DTEXTURE9 pTexture, LPD3DXTEXTURESHADER pTextureShader)
			{

#if ( D3DX_SDK_VERSION < 24 ) 
				// directly link functions, old d3d sdks didn't try to load external dlls
				// when linking to the d3dx9.lib
#pragma comment (lib, "d3dx9.lib")
#pragma comment (lib, "d3d9.lib")

				return D3DXFillTextureTX(pTexture, pTextureShader);
#else
				{
					// try to load shader functions from the dll and print error if failed.

					typedef HRESULT(WINAPI* D3DXFillTextureTXFunction)(LPDIRECT3DTEXTURE9  pTexture, LPD3DXTEXTURESHADER pTextureShader);

					static bool LoadFailed = false;
					static D3DXFillTextureTXFunction pFn = 0;

					if (!pFn && !LoadFailed)
					{
						pFn = (D3DXFillTextureTXFunction)getProcAdressOfDXFunction("D3DXFillTextureTX");

						if (!pFn)
						{
							LoadFailed = true;
							os::Printer::log("Could not load effect function D3DXFillTextureTX from dll, function disabled", ELL_ERROR);
						}
					}

					if (pFn)
					{
						// call already loaded function
						return (*pFn)(pTexture, pTextureShader);
					}
				}
#endif // D3DX_SDK_VERSION < 24

				return 0;
			}
			static HRESULT stubD3DXCreateTextureFromFile(LPDIRECT3DDEVICE9 pDevice, LPCTSTR pSrcFile, LPDIRECT3DTEXTURE9* pTexture)
			{

#if ( D3DX_SDK_VERSION < 24 ) 
				// directly link functions, old d3d sdks didn't try to load external dlls
				// when linking to the d3dx9.lib
#pragma comment (lib, "d3dx9.lib")
#pragma comment (lib, "d3d9.lib")

				return D3DXCreateTextureFromFile(pDevice, pSrcFile, pTexture);
#else
				{
					// try to load shader functions from the dll and print error if failed.

					typedef HRESULT(WINAPI* D3DXCreateTextureFromFileFunction)(LPDIRECT3DDEVICE9 pDevice, LPCTSTR pSrcFile, LPDIRECT3DTEXTURE9* pTexture);

					static bool LoadFailed = false;
					static D3DXCreateTextureFromFileFunction pFn = 0;

					if (!pFn && !LoadFailed)
					{
						pFn = (D3DXCreateTextureFromFileFunction)getProcAdressOfDXFunction("D3DXCreateTextureFromFileA");

						if (!pFn)
						{
							LoadFailed = true;
							os::Printer::log("Could not load effect function D3DXCreateTextureFromFileA from dll, function disabled", ELL_ERROR);
						}
					}

					if (pFn)
					{
						// call already loaded function
						return (*pFn)(pDevice, pSrcFile, pTexture);
					}
				}
#endif // D3DX_SDK_VERSION < 24

				return 0;
			}
			static HRESULT stubD3DXCreateCubeTextureFromFile(LPDIRECT3DDEVICE9 pDevice, LPCTSTR pSrcFile, LPDIRECT3DCUBETEXTURE9* pTexture)
			{

#if ( D3DX_SDK_VERSION < 24 ) 
				// directly link functions, old d3d sdks didn't try to load external dlls
				// when linking to the d3dx9.lib
#pragma comment (lib, "d3dx9.lib")
#pragma comment (lib, "d3d9.lib")

				return D3DXCreateCubeTextureFromFile(pDevice, pSrcFile, pTexture);
#else
				{
					// try to load shader functions from the dll and print error if failed.

					typedef HRESULT(WINAPI* D3DXCreateCubeTextureFromFileFunction)(LPDIRECT3DDEVICE9 pDevice, LPCTSTR pSrcFile, LPDIRECT3DCUBETEXTURE9* pTexture);

					static bool LoadFailed = false;
					static D3DXCreateCubeTextureFromFileFunction pFn = 0;

					if (!pFn && !LoadFailed)
					{
						pFn = (D3DXCreateCubeTextureFromFileFunction)getProcAdressOfDXFunction("D3DXCreateCubeTextureFromFileA");

						if (!pFn)
						{
							LoadFailed = true;
							os::Printer::log("Could not load effect function D3DXCreateCubeTextureFromFileA from dll, function disabled", ELL_ERROR);
						}
					}

					if (pFn)
					{
						// call already loaded function
						return (*pFn)(pDevice, pSrcFile, pTexture);
					}
				}
#endif // D3DX_SDK_VERSION < 24

				return 0;
			}
			static HRESULT stubD3DXCreateVolumeTextureFromFile(LPDIRECT3DDEVICE9 pDevice, LPCTSTR pSrcFile, LPDIRECT3DVOLUMETEXTURE9* pTexture)
			{

#if ( D3DX_SDK_VERSION < 24 ) 
				// directly link functions, old d3d sdks didn't try to load external dlls
				// when linking to the d3dx9.lib
#pragma comment (lib, "d3dx9.lib")
#pragma comment (lib, "d3d9.lib")

				return D3DXCreateVolumeTextureFromFile(pDevice, pSrcFile, pTexture);
#else
				{
					// try to load shader functions from the dll and print error if failed.

					typedef HRESULT(WINAPI* D3DXCreateVolumeTextureFromFileFunction)(LPDIRECT3DDEVICE9 pDevice, LPCTSTR pSrcFile, LPDIRECT3DVOLUMETEXTURE9* pTexture);

					static bool LoadFailed = false;
					static D3DXCreateVolumeTextureFromFileFunction pFn = 0;

					if (!pFn && !LoadFailed)
					{
						pFn = (D3DXCreateVolumeTextureFromFileFunction)getProcAdressOfDXFunction("D3DXCreateVolumeTextureFromFileA");

						if (!pFn)
						{
							LoadFailed = true;
							os::Printer::log("Could not load effect function D3DXCreateVolumeTextureFromFileA from dll, function disabled", ELL_ERROR);
						}
					}

					if (pFn)
					{
						// call already loaded function
						return (*pFn)(pDevice, pSrcFile, pTexture);
					}
				}
#endif // D3DX_SDK_VERSION < 24

				return 0;
			}
		};


	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __C_D3D9_EFFECT_CORE_HELPER_H_INCLUDED__