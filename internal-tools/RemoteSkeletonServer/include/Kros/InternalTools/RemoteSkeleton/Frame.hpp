#ifndef Kros_InternalTools_RemoteSkeleton_Frame_hpp
#define Kros_InternalTools_RemoteSkeleton_Frame_hpp

#include "Pose.hpp"
#include "Arm.hpp"

namespace Kros::InternalTools::RemoteSkeleton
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
