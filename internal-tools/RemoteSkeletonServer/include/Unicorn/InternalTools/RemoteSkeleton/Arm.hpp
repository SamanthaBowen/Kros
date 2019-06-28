#ifndef Unicorn_InternalTools_RemoteSkeleton_Arm_hpp
#define Unicorn_InternalTools_RemoteSkeleton_Arm_hpp

#include "bool64.hpp"
#include "Pose.hpp"
#include "Hand.hpp"

namespace Unicorn::InternalTools::RemoteSkeleton
{
	struct Arm
	{
		Pose Elbow;
		Pose Wrist;
		Hand Hand_;
		bool64 IsValid;

		Arm();
	};

	static_assert
	(
		std::is_standard_layout<Arm>::value and
		sizeof(Arm) ==
			sizeof(Pose) +
			sizeof(Pose) +
			sizeof(Hand) +
			sizeof(uint64_t)
	);

	inline Arm::Arm() :
		IsValid(false)
	{
	}
}

#endif
