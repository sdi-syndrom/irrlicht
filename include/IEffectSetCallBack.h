// Copyright (C) 2002-2006 Nikolaus Gebhardt
// This file is part of the "Irrlicht Engine".
// For conditions of distribution and use, see copyright notice in irrlicht.h

#ifndef __I_EFFECT_SET_CALLBACT_H_INCLUDED__
#define __I_EFFECT_SET_CALLBACT_H_INCLUDED__

#include "IReferenceCounted.h"

namespace irr
{
namespace video  
{
	class IEffectMaterialRendererServices;

//! Interface making it possible to set constants for gpu programs every frame. 
/** Implement this interface in an own class and pass a pointer to it to one of the methods in
 IGPUProgrammingServices when creating a shader. The OnSetConstants method will be called
 every frame now. */
class IEffectSetCallBack : public virtual IReferenceCounted
{
public:
	//! Called by the engine when the vertex and/or pixel shader constants for an material renderer should be set.
	/*
	 \param services: Pointer to an interface providing methods to set the constants for the shader.
	 \param userData: Userdata int which can be specified when creating the shader.
	*/
	virtual void OnSetValues(IEffectMaterialRendererServices* services, s32 userData) = 0;
};


} // end namespace video
} // end namespace irr

#endif


