// Copyright (C) 2024 Oliver Klems

#ifndef __I_WINPAINT_CALLBACK_H_INCLUDED__
#define __I_WINPAINT_CALLBACK_H_INCLUDED__

#include "IReferenceCounted.h"

namespace irr
{

	//! Interface making it possible to execute an OnPaint callback to optimize the window drawing. 
	class IWinPaintCallBack : public virtual IReferenceCounted
	{
	public:

		//! Destructor.
		virtual ~IWinPaintCallBack() {}

		//! Called by the engine when WM_PAINT was called.
		virtual void OnPaint() = 0;
	};


} // end namespace irr

#endif


