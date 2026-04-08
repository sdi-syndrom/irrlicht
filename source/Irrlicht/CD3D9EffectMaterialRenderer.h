// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#ifndef __C_D3D9_EFFECT_MATERIAL_RENDERER_H_INCLUDED__
#define __C_D3D9_EFFECT_MATERIAL_RENDERER_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

#include <d3dx9shader.h>
#include "IGPUProgrammingServices.h"
#include "IEffectMaterialRenderer.h"
#include "IEffectMaterialRendererServices.h"
#include "CD3D9EffectFormatHelper.h"
#include "SD3D9Effect.h"
#include "irrArray.h"
#include "irrString.h"
#include "IWriteFile.h"
#include "IVideoDriver.h"
#include "ICameraSceneNode.h"
#include "D3D9EffectPassType.h"

namespace irr
{
namespace io
{
	class IFileSystem;
}

namespace scene
{
	class IRenderPipeline;
}
	
namespace video
{

class IVideoDriver;
class IEffectSetCallBack;
class CD3D9EffectInclude;

enum EffectScriptExternal
{
	ESE_DUMMY = 0,
	ESE_COLOR,
	/*...*/
};

class CD3D9EffectMaterialRenderer : public IEffectMaterialRenderer
{
public:

	//! Public constructor
	CD3D9EffectMaterialRenderer(core::array<IDirect3DDevice9*> d3ddev, 
		video::IVideoDriver *driver,
		irr::io::IFileSystem* io,
		s32& outMaterialTypeNr, 
		const c8* effectProgram,
		bool preShader = true,
		bool asObjectEffect = false,
		IEffectSetCallBack* callback = 0, 
		s32 userData = 0);

	//! Destructor
	virtual ~CD3D9EffectMaterialRenderer();

	//! Event receiver
	virtual bool OnEvent(SEvent event);

	//!sets the effect technique.
	//! \param name: Name of the technique
	virtual bool setEffectTechnique(const c8* name);

	//! sets a variable in the effect. 
	//! \param name: Name of the variable
	//! \param floats: Pointer to array of floats
	//! \param count: Amount of floats in array.
	virtual bool setEffectValue(const c8* name, const f32* data, int count);

	//! Sets an effect string.
	//! \param name: Name of the variable
	//! \param data: Pointer to array of chars
	//! \return: Returns true if successful.
	virtual bool setEffectString(const c8* name, const c8* data);

	//! sets a texture in the effect. 
	//! \param name: Name of the variable
	//! \param texture: Pointer to a texture 
	virtual bool setEffectTexture(const c8* name, video::ITexture* texture);	

	//! Called every time before a new bunch of geometry is being drawn using this material with
	virtual bool OnSetConstant(IEffectMaterialRendererServices* service);

	//! Call to reset all states
	virtual bool resetEffect();

	//! Call to execute the script
	//! Returns the output texture produced by the effect (or NULL if rendering to backbuffer)
	virtual video::ITexture* executeEffect(scene::IRenderPipeline* _smgr, video::ITexture *oldTex = NULL);

	//! Returns the pass count
	s32 getPassCount();

	//! Returns the pass id with the given index
	u32 getPassId(s32 _idx);

	//! Call to start an effect 
	virtual bool beginEffect(u32 &passCount);

	//! Call to end an effect 
	virtual bool endEffect();

	//! Execute the pass script
	virtual E_PassDrawType executePassScript(u32 pass, scene::IRenderPipeline* _smgr, video::ITexture* oldTex = NULL);

	//! Pre sets of all script available constants
	virtual void preSetConstants();

	//! Call to render an effect pass
	virtual bool beginPass();

	//! Call to commit all changes
	virtual bool commitChanges();

	//! Call to swap the rendererd effect to the render pipeline
	virtual bool endPass();

	//! Returns the effect material type
	EffectPassType getEffectPassType();

	//! Returns the specified enumed light
	bool getSpecifiedLight(video::E_LIGHT_TYPE _type, int _num, video::SLight& _light);

	//! Get the output texture (used for effect chaining Pre->Std->Post)
	video::ITexture* getOutputTexture() const { return m_outputTexture; }

	//! Set the output texture (used for effect chaining Pre->Std->Post)
	void setOutputTexture(video::ITexture* tex) { m_outputTexture = tex; }

private:
	DWORD buildShaderFlags(bool preShader) const;
	bool loadEffectsForAllDevices(core::array<IDirect3DDevice9*>& devices, bool preShader);
	bool loadSingleEffect(IDirect3DDevice9* device, u32 idx, DWORD flags, CD3D9EffectInclude& include);
	bool initializeTechnique(u32 deviceCount);
	bool setEffectTechniqueForDevice(u32 deviceIdx, const c8* name);
	void registerCallbackAndMaterial(s32& outMaterialTypeNr);
	void cleanup();

	void resetViewPortPixelSize();
	void setClearColor(const float4& color);
	void setClearDepth(float depth);
	void setTargetTexture(const core::stringc& textureName, video::ITexture* validTexture);
	void setRenderPort(scene::IRenderPipeline* renderPipeline, ID3DXEffect* effect, const core::stringc& portId);

	//! set the surface to the effect by name (creats an internal texture
	bool setEffectSurface(const c8* name, IDirect3DSurface9* surface);

	//! set the texture to the effect by name
	bool setEffectTexture(const c8* name, IDirect3DBaseTexture9* texture);
	
	//! Sets the light position
	void setLightPosition(SD3D9BaseGlobalTweakable* bgt, const core::matrix4& view, const core::matrix4& world, const video::SLight& light);

	//! Sets the camera position
	void setCameraPosition(SD3D9BaseGlobalTweakable* bgt, const core::matrix4& view, const core::matrix4& world, scene::ICameraSceneNode* node);

	//! Sets the light direction
	void setLightDirection(SD3D9BaseGlobalTweakable* bgt, const core::matrix4& view, const core::matrix4& world, const video::SLight& light);

	//! Sets the camera direction
	void setCameraDirection(SD3D9BaseGlobalTweakable* bgt, const core::matrix4& view, const core::matrix4& world, scene::ICameraSceneNode* node);

	//! Set a value by the handle.
	void setValueByHandle(D3DXHANDLE _hndl, float *val, u32 count);

	//! Set a value by the handle.
	void setTextureByHandle(D3DXHANDLE _hndl, IDirect3DBaseTexture9 *_texture);
	
	//! Set a value by the handle.
	void setStringByHandle(D3DXHANDLE _hndl, const core::stringc &_val);

	//! Set a value by the semantic name.
	bool setValueBySemanticName(const core::stringc &_name, float *val, u32 count);
	
	//! Set a texure by the semantic name.
	void setTextureBySemanticName(const core::stringc &_name, IDirect3DBaseTexture9 *_texture);

	//! Set a string by the semantic name.
	void setStringBySemanticName(const core::stringc &_name, const core::stringc &_val);

	//! Determines if a parameter with semantic name exist
	bool isParamWithSemanticName(const core::stringc &_name);

	//! Sets all global tweakable and none tweakables parameters
	void setScriptGlobals(SD3D9Effect _efData);

	// Helper methods for setScriptGlobals optimization
	void setMatrixValue(const c8* name, const core::matrix4& matrix);
	void setMatrixTranspose(const c8* name, const core::matrix4& matrix);
	void setMatrixInverse(const c8* name, const core::matrix4& matrix);
	void setMatrixInverseTranspose(const c8* name, const core::matrix4& matrix);
	
	void handleLightColor(SD3D9BaseGlobalTweakable* bgt, const video::SLight& light, video::E_GlobalTweakableSemanticTypes colorType);
	void handleMaterialColor(SD3D9BaseGlobalTweakable* bgt, const D3DMATERIAL9& material, video::E_GlobalTweakableSemanticTypes colorType);

	//! Renders a cube map by executing the pass 6 times (once per face)
	//! Automatically handles view/projection matrices and render target switching
	void renderCubeMapPass(scene::IRenderPipeline* renderPipeline, video::ITexture* cubeMapTexture, const SD3D9EffectScriptLoop& scriptLoopCmd);

private:
	// Helper structure for cached matrix calculations
	struct CachedMatrices
	{
		const core::matrix4& world;
		const core::matrix4& view;
		const core::matrix4& projection;
		
		core::matrix4 worldView;
		core::matrix4 viewProjection;
		core::matrix4 worldViewProjection;
		
		bool worldViewCached = false;
		bool viewProjectionCached = false;
		bool worldViewProjectionCached = false;
		
		CachedMatrices(const core::matrix4& w, const core::matrix4& v, const core::matrix4& p)
			: world(w), view(v), projection(p) {}
		
		const core::matrix4& getWorldView()
		{
			if (!worldViewCached)
			{
				worldView = world * view;
				worldViewCached = true;
			}
			return worldView;
		}
		
		const core::matrix4& getViewProjection()
		{
			if (!viewProjectionCached)
			{
				viewProjection = view * projection;
				viewProjectionCached = true;
			}
			return viewProjection;
		}
		
		const core::matrix4& getWorldViewProjection()
		{
			if (!worldViewProjectionCached)
			{
				worldViewProjection = projection * view * world;
				worldViewProjectionCached = true;
			}
			return worldViewProjection;
		}
	};

protected:

	core::array<SD3D9Effect>	pEffects;

	video::IEffectMaterialRendererServices *Service;
	video::IVideoDriver* Driver;
	irr::io::IFileSystem* IO; 
	IEffectSetCallBack* CallBack;
	s32 UserData;
	

	core::stringc				m_currentEffect;

	bool						m_isNewRenderTarget;

	float4 			m_leftMouse;
	float4 			m_rightMouse;

	s32				m_matNum;

	core::vector3df m_oldCamPos; //used by renderport
	core::vector3df m_oldCamTarget; //used by renderport
	bool			m_isObject;
	const c8*		m_effectProgram;

private:
	s32				m_currentPass;
	video::ITexture* m_outputTexture; // Stores the output RT of this effect

	struct SCameraInfo
	{
		SCameraInfo() : isSet(false) {}

		void set(const core::vector3df& _pos, const core::vector3df& _target, const core::vector3df& _up)
		{
			isSet = true;
			pos = _pos;
			target = _target;
			up = _up;
		}
		void setCamera(scene::ICameraSceneNode* cam)
		{
			if (cam)
			{
				set(cam->getPosition(), cam->getTarget(), cam->getUpVector());
			}
		}
		void updateCamera(scene::ICameraSceneNode* cam)
		{
			if (cam && isSet)
			{
				cam->setPosition(pos);
				cam->setTarget(target);
				cam->setUpVector(up);
				cam->updateAbsolutePosition();
				isSet = false;
			}
		}
		bool isSet;
		core::vector3df pos;
		core::vector3df target;
		core::vector3df up;
	} m_cameraInfo;
};


} // end namespace video
} // end namespace irr

#endif
#endif
#endif

