#ifndef Unicorn_InternalTools_RemoteSkeleton_Frame_hpp
#define Unicorn_InternalTools_RemoteSkeleton_Frame_hpp

#include <Unicorn/Utils/Math/Pose.hpp>

#include "Arm.hpp"

namespace Unicorn::InternalTools::RemoteSkeleton
{
	struct Frame
	{
		Arm LeftArm;
		Arm RightArm;
	};

	static_assert
	(
		std::is_standard_layout_v<Frame> and
		sizeof(Frame) ==
			sizeof(Arm) +
			sizeof(Arm)
	);

	static_assert
	(
		std::is_standard_layout_v<Unicorn::Utils::Math::Pose> and
		sizeof(Unicorn::Utils::Math::Pose) ==
			3*sizeof(double) +
			4*sizeof(double)
	);
}

#endif
