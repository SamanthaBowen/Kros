#ifndef Unicorn_Xr_Input_Skeletons_Arm_hpp
#define Unicorn_Xr_Input_Skeletons_Arm_hpp

#include "Unicorn/Xr/Handedness.hpp"

#include "Joint.hpp"
#include "Bone.hpp"
#include "Hand.hpp"

namespace Unicorn::Xr::Input::Skeletons
{
	/*!
		\brief Represents an arm of the Skeleton.
	*/
	class Arm
	{
		public:
			Joint Shoulder;
			Bone UpperArm;
			Joint Elbow;
			Bone Forearm;
			Joint Wrist;
			Hand Hand;

			Arm(Handedness side);
	};
}

#endif
