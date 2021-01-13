#ifndef Kros_XrUi_Input_Skeletons_Arm_hpp
#define Kros_XrUi_Input_Skeletons_Arm_hpp

#include "Kros/XrUi/Handedness.hpp"

#include "Joint.hpp"
#include "Bone.hpp"
#include "Hand.hpp"

namespace Kros::XrUi::Input::Skeletons
{
	//! \brief Represents an arm of the Skeleton.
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
