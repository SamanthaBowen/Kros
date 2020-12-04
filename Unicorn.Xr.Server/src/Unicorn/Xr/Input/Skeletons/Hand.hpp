#ifndef Unicorn_Xr_Input_Skeletons_Hand_hpp
#define Unicorn_Xr_Input_Skeletons_Hand_hpp

#include "Unicorn/Xr/Handedness.hpp"

#include "Bone.hpp"
#include "HandSurface.hpp"
#include "Thumb.hpp"
#include "Finger.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	class Joint;

	//! \brief Represents a hand of an Arm.
	class Hand
	{
		public:
			Bone Carpus;
			HandSurface Palm;
			HandSurface Back;
			Thumb Thumb;
			Finger FirstFinger;		//!< The first finger, also called the index finger.
			Finger SecondFinger;	//!< The second finger, also called the middle finger.
			Finger ThirdFinger;		//!< The third finger, also called the ring finger.
			Finger ForthFinger;		//!< The forth finger, also called the pinky.

			Hand(Handedness side, Joint *wrist);
	};
}

#endif
