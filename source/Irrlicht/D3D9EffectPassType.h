#ifndef __C_D3D9_EFFECT_PASS_TYPE_H_INCLUDED__
#define __C_D3D9_EFFECT_PASS_TYPE_H_INCLUDED__

#include "IrrCompileConfig.h"
#ifdef _IRR_WINDOWS_

#ifdef _IRR_COMPILE_WITH_DIRECT3D_9_

namespace irr
{
	namespace video
	{
		enum EffectPassType
		{
			EPT_DUMMY = 0,
			EPT_OBJECT,
			EPT_PRESCENE,
			EPT_STANDARDSCENE,
			EPT_POSTSCENE,
			EPT_PRESCENEOROBJECT,
			EPT_SCENEOROBJECT,
			EPT_POSTSCENEOROBJECT,
			/*...*/
		};
	}
}
#endif
#endif
#endif

