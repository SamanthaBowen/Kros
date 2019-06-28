#ifndef Unicorn_InternalTools_RemoteSkeleton_Arm_hpp
#define Unicorn_InternalTools_RemoteSkeleton_Arm_hpp

#include <Unicorn/Utils/Math/Pose.hpp>

#include "bool64.hpp"
#include "Hand.hpp"

namespace Unicorn::InternalTools::RemoteSkeleton
{
	struct Arm
	{
		Unicorn::Utils::Math::Pose Elbow;
		Unicorn::Utils::Math::Pose Wrist;
		Hand Hand_;
		bool64 IsValid;

		Arm();
	};

	static_assert
	(
		std::is_standard_layout_v<Arm> and
		sizeof(Arm) ==
			sizeof(Unicorn::Utils::Math::Pose) +
			sizeof(Unicorn::Utils::Math::Pose) +
			sizeof(Hand) +
			sizeof(uint64_t)
	);

	inline Arm::Arm() :
		IsValid(false)
	{
	}
}

#endif
