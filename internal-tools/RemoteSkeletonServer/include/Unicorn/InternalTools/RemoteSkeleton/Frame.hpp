#ifndef Unicorn_InternalTools_RemoteSkeleton_Frame_hpp
#define Unicorn_InternalTools_RemoteSkeleton_Frame_hpp

#include "Pose.hpp"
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
		std::is_standard_layout<Frame>::value and
		sizeof(Frame) ==
			sizeof(Arm) +
			sizeof(Arm)
	);
}

#endif
