#ifndef __S_D3D9_EFFECT_H_INCLUDED__
#define __S_D3D9_EFFECT_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include <d3dx9effect.h>
#include "irrArray.h"
#include "irrString.h"
#include "irrMap.h"
#include "CD3D9Texture.h"
#include "IVideoDriver.h"
#include "CD3D9EffectDetailExtractor.h"
#include "SD3D9EffectTechnique.h"
#include "SD3D9TextureToName.h"
#include "SD3D9EffectDescription.h"	
#include "SD3D9GlobalTweakables.h"
#include "os.h"

namespace irr
{
	namespace io { 
		class IFileSystem; 
	}
	namespace video
	{
		class SD3D9Effect
		{
		public:
			SD3D9Effect()
				: m_Effect(NULL)
				, m_deviceID(0)
				, m_Driver(NULL)
				, m_fileName("")
				, m_globalTweakables()
				, m_textures()
				, m_technique()
				, m_effectDesc()
				, m_isSceneEffect(false)
				, m_fileSystem(NULL)
			{
			}
			SD3D9Effect(IVideoDriver* _driver, const core::stringc& _fileName, irr::io::IFileSystem* _fileSystem, ID3DXEffect* _effect, u32 _deviceID, bool _isSceneEffect)
				: m_Effect(_effect)
				, m_deviceID(_deviceID)
				, m_fileName(_fileName)
				, m_Driver(_driver)
				, m_isSceneEffect(_isSceneEffect)
				, m_globalTweakables()
				, m_textures()
				, m_technique()
				, m_effectDesc()
				, m_fileSystem(_fileSystem)
			{
				if(!CD3D9EffectDetailExtractor::extractEffectDetails(*this))
				{
					os::Printer::log("Could not read SAS comparable params, functions or techniques!", ELL_ERROR);
				}
				getInfo();
			}
			SD3D9Effect(const SD3D9Effect& _other)
				: m_Effect(_other.m_Effect)
				, m_deviceID(_other.m_deviceID)
				, m_fileName(_other.m_fileName)
				, m_Driver(_other.m_Driver)
				, m_isSceneEffect(_other.m_isSceneEffect)
				, m_globalTweakables(_other.m_globalTweakables)
				, m_textures(_other.m_textures)
				, m_technique(_other.m_technique)
				, m_effectDesc(_other.m_effectDesc)
				, m_fileSystem(_other.m_fileSystem)
			{
			}
			SD3D9Effect& operator=(const SD3D9Effect& _other)
			{
				if (this != &_other)
				{
					m_Effect = _other.m_Effect;
					m_deviceID = _other.m_deviceID;
					m_fileName = _other.m_fileName;
					m_Driver = _other.m_Driver;
					m_isSceneEffect = _other.m_isSceneEffect;
					m_globalTweakables = _other.m_globalTweakables;
					m_textures = _other.m_textures;
					m_technique = _other.m_technique;
					m_effectDesc = _other.m_effectDesc;
					m_fileSystem = _other.m_fileSystem;
				}
				return *this;
			}
			~SD3D9Effect()
			{
			}

			const bool isDXEffectValid() const
			{
				return m_Effect != NULL;
			}

			void Release()
			{
				if (m_Effect)
					m_Effect->Release();
				m_Effect = NULL;

				for (u32 idx = 0; idx < m_globalTweakables.size(); ++idx)
				{
					if (m_globalTweakables[idx])
						delete m_globalTweakables[idx];
				}
				for (u32 idx = 0; idx < m_textures.size(); ++idx)
				{
					m_textures[idx].drop();
				}

				m_globalTweakables.clear();
				m_textures.clear();
				m_technique.clear();
				m_effectDesc.reset();
				m_Driver = NULL;
			}

			void addTechnique(const core::stringc& _name,
				const core::stringc& _scriptClass,
				const core::stringc& _scriptOrder,
				const core::stringc& _scriptOutput,
				const core::stringc& _script)
			{
				m_technique.push_back(SD3D9EffectTechnique(_name, _scriptClass, _scriptOrder, _scriptOutput, _script));
			}

			const bool hasTechnique(const core::stringc& _name) const
			{
				for (u32 idx = 0; idx < m_technique.size(); ++idx)
				{
					if (m_technique[idx].isName(_name))
						return true;
				}
				return false;
			}

			SD3D9EffectTechnique* getTechnique(const core::stringc& _name)
			{
				for (u32 idx = 0; idx < m_technique.size(); ++idx)
				{
					if (m_technique[idx].isName(_name))
						return &m_technique[idx];
				}
				return NULL;
			}

			const bool hasTechniqueValidScript(const core::stringc& _name) const
			{
				for (u32 idx = 0; idx < m_technique.size(); ++idx)
				{
					if (m_technique[idx].isName(_name)
						&& m_technique[idx].m_techniqueDesc.isValidScript())
						return true;
				}
				return false;
			}

			const u32 getTechniqueIndex(const core::stringc& _name) const
			{
				for (u32 idx = 0; idx < m_technique.size(); ++idx)
				{
					if (m_technique[idx].isName(_name))
						return idx;
				}
				return 0;
			}

			void addTexture(const core::stringc& _name, IDirect3DBaseTexture9* _texture)
			{
				m_textures.push_back(SD3D9TextureToName(_name, _texture));
			}
			void addTexture(const core::stringc& _name, ITexture* _texture)
			{
				m_textures.push_back(SD3D9TextureToName(_name, _texture));
			}
			IDirect3DBaseTexture9* getStdTexture(const core::stringc& _name)
			{
				for (u32 idx = 0; idx < m_textures.size(); ++idx) {
					if (m_textures[idx].isNameAndType(_name, SD3D9TextureToName::DIRECT3D_TEXTURE))
						return m_textures[idx].m_texture;
				}
				return NULL;
			}
			video::ITexture* getTargetTexture(const core::stringc& _name)
			{
				for (u32 idx = 0; idx < m_textures.size(); ++idx) {
					if (m_textures[idx].isNameAndType(_name, SD3D9TextureToName::IRRLICHT_TEXTURE))
						return m_textures[idx].m_targetTexture;
				}
				return NULL;
			}

			void colorFillAllRTTextures(SColor color)
			{
				IDirect3DDevice9* dev = NULL;
				m_Effect->GetDevice(&dev);
				for (u32 idx = 0; idx < m_textures.size(); ++idx)
				{
					if (m_textures[idx].isType(SD3D9TextureToName::IRRLICHT_TEXTURE))
					{
						if(m_textures[idx].m_targetTexture->isCubeMap()) 
						{
							CD3D9Texture* tex = ((CD3D9Texture*)m_textures[idx].m_targetTexture);
							//dev->ColorFill(tex->getRenderTargetSurface(m_deviceID),NULL, color.color);
							dev->ColorFill(tex->getRenderTargetSurface(), NULL, color.color);
						}
						else 
						{
							CD3D9Texture* tex = ((CD3D9Texture*)m_textures[idx].m_targetTexture);
							//dev->ColorFill(tex->getRenderTargetSurface(m_deviceID),NULL, color.color);
							dev->ColorFill(tex->getRenderTargetSurface(), NULL, color.color);

						}
					}
				}
				dev->Release();
			}

			void setEffectDescription(const core::stringc& _scriptClass,
				const core::stringc& _scriptOrder,
				const core::stringc& _scriptOutput,
				const core::stringc& _script) {
				m_effectDesc = SD3D9EffectDescription(_scriptClass, _scriptOrder, _scriptOutput, _script);
			}

			const core::stringc getCurrentTechniqueName() const {
				return m_effectDesc.m_currentTechniqueName;
			}

			SD3D9EffectTechnique getCurrentTechnique() {
				return m_technique[m_effectDesc.m_currentTechniqueIndex];
			}

			void selectCurrentTechnique(const core::stringc& _techniqueName) {
				for (u32 idx = 0; idx < m_technique.size(); ++idx) {
					if (m_technique[idx].isName(_techniqueName)) {
						m_effectDesc.m_currentTechniqueName = _techniqueName;
						m_effectDesc.m_currentTechniqueIndex = idx;
						printf("Technique %s selected id: %d\n", _techniqueName.c_str(), m_effectDesc.m_currentTechniqueIndex);
						break;
					}
				}
			}

			void addGlobalTweakable(SD3D9BaseGlobalTweakable* _tweakable)
			{
				m_globalTweakables.push_back(_tweakable);
			}

			EffectPassType getEffectPassType() {
				return m_effectDesc.getEffectPassType();
			}

			void getInfo() {
				printf("Technique count: %u\n", m_technique.size());

				for (u32 idx = 0; idx < m_technique.size(); ++idx)
				{
					printf("Technique: %s\n", m_technique[idx].m_techniqueName.c_str());
					printf("ScriptClass: %s\n", m_technique[idx].m_techniqueDesc.m_ScriptClass.c_str());
					printf("ScriptOrder: %s\n", m_technique[idx].m_techniqueDesc.m_ScriptOrder.c_str());
					printf("ScriptOutput: %s\n", m_technique[idx].m_techniqueDesc.m_ScriptOutput.c_str());
					printf("Passcount: %u\n", m_technique[idx].m_pass.size());
				}
			}

			core::array<SD3D9TextureToName>			m_textures;
			core::array<SD3D9EffectTechnique>		m_technique;
			core::array<SD3D9BaseGlobalTweakable*>	m_globalTweakables;
			SD3D9EffectDescription					m_effectDesc;

			//! File name of the effect for further reference
			core::stringc							m_fileName;

			//! Effect pointer
			ID3DXEffect* m_Effect;
			IVideoDriver* m_Driver;

			//device id
			u32										m_deviceID;
			bool									m_isSceneEffect;
			irr::io::IFileSystem*					m_fileSystem;
		};

	} // end namespace video
} // end namespace irr

#endif // _IRR_COMPILE_WITH_DIRECT3D_9_
#endif // _IRR_WINDOWS_
#endif // __S_D3D9_EFFECT_H_INCLUDED__
