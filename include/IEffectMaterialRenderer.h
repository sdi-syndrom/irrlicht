// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#ifndef __I_EFFECT_MATERIAL_RENDERER_H_INCLUDED__
#define __I_EFFECT_MATERIAL_RENDERER_H_INCLUDED__

#include "IReferenceCounted.h"
#include "SMaterial.h"
#include "IEventReceiver.h"
#include "IVideoDriver.h"

namespace irr
{
	namespace scene
	{
		class IRenderPipeline;
	}
namespace video  
{

class IEffectMaterialRendererServices;
class ITexture;


//!	Interface for material effect rendering.
class IEffectMaterialRenderer : public virtual IReferenceCounted
{
public:

	//! destructor
	virtual ~IEffectMaterialRenderer() {}

	//! OnEvent
	virtual bool OnEvent(SEvent event) {return false;};

	//! Called every time before a new bunch of geometry is being drawn using this material with
	virtual bool OnSetConstant(IEffectMaterialRendererServices* service) { return true; };

	//! Call to execute the script
	//! Returns the output texture produced by the effect (or NULL if rendering to backbuffer)
	virtual video::ITexture* executeEffect(scene::IRenderPipeline* _smgr, video::ITexture* oldTex = NULL) { return NULL; };

	//! sets the effect technique by name
	virtual bool setEffectTechnique(const c8* name) { return true; };

	//! sets a variable in the effect. 
	//! \param name: Name of the variable
	//! \param floats: Pointer to array of floats
	//! \param count: Amount of floats in array.
	virtual bool setEffectValue(const c8* name, const f32* data, int count) { return true; };

	//! Sets an effect string.
	//! \param name: Name of the variable
	//! \param data: Pointer to array of chars
	//! \return: Returns true if successful.
	virtual bool setEffectString(const c8* name, const c8* data) { return true; };

	//! sets a texture in the effect. 
	//! \param name: Name of the variable
	//! \param texture: Pointer to a texture 
	virtual bool setEffectTexture(const c8* name, video::ITexture* texture) { return true; };

	//! Pre sets of all script available constants
	virtual void preSetConstants() {};

	//! Call to render an effect pass
	virtual bool beginPass() { return true; };

	//! Call to commit all changes
	virtual bool commitChanges() { return true; };

	//! Call to swap the rendererd effect to the render pipeline
	virtual bool endPass() { return true; };

	//! Call to set the render pipeline
	virtual bool isSceneGeometryPass() { return SceneGeometryPass; };
	//! Sets the scene geometry pass
	virtual void setSceneGeometryPass(bool pass) { SceneGeometryPass = pass; };
protected:

	u32 deviceIndex;
	IEffectMaterialRendererServices *s;
	bool SceneGeometryPass;
};


} // end namespace video
} // end namespace irr

#endif

