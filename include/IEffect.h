#ifndef __I_EFFECT_H_INCLUDED__
#define __I_EFFECT_H_INCLUDED__

namespace irr
{
	namespace video
	{
		class IEffect
		{
		public:

			//! Destructor
			virtual ~IEffect() {}

			virtual void applyEffect() = 0;
		};
	}
}

#endif // __I_EFFECT_H_INCLUDED__