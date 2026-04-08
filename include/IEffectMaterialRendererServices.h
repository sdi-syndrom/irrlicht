// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#ifndef __I_EFFECT_MATERIAL_RENDERER_SERVICES_H_INCLUDED__
#define __I_EFFECT_MATERIAL_RENDERER_SERVICES_H_INCLUDED__

#include "SMaterial.h"
#include "S3DVertex.h"

namespace irr
{
namespace video  
{

class IVideoDriver;

//! Interface providing some methods for changing advanced, internal states of a IVideoDriver.
class IEffectMaterialRendererServices
{
public: 

	//! destructor
	virtual ~IEffectMaterialRendererServices() {}

	//! Sets the effect technique.
	//! \param name: Name of the effect technique.
	//! \return: Returns true if successful.
	virtual bool setEffectTechnique(const c8* name) = 0;

	//! Sets an effect value.
	//! \param name: Name of the variable
	//! \param data: Pointer to array of floats
	//! \param count: Amount of floats in array.
	//! \return: Returns true if successful.
	virtual bool setEffectValue(const c8* name, const f32* data, int count) = 0;

	//! Sets an effect string.
	//! \param name: Name of the variable
	//! \param data: Pointer to array of chars
	//! \return: Returns true if successful.
	virtual bool setEffectString(const c8* name, const c8* data) = 0;

	//! Sets an effect texture.
	//! \param name: Name of the variable
	//! \param texture: Pointer to a texture
	//! \return: Returns true if successful.
	virtual bool setEffectTexture(const c8* name, ITexture* texture) = 0;

	//! Returns a pointer to the IVideoDriver interface
	virtual IVideoDriver* getVideoDriver() = 0;
};

} // end namespace video
} // end namespace irr

#endif

