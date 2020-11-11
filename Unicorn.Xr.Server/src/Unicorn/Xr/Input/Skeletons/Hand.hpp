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

	/*!
		\brief Represents a hand of an Arm.
	*/
	class Hand
	{
		public:
			Bone Carpus;
			HandSurface Palm;
			HandSurface Back;
			Thumb Thumb;
			Finger FirstFinger;
			Finger SecondFinger;
			Finger ThirdFinger;
			Finger ForthFinger;

			Hand(Handedness side, Joint *wrist);
	};
}

#endif
