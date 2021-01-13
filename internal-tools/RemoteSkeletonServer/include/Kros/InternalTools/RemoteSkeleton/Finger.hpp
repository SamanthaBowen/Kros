#ifndef Unicorn_InternalTools_RemoteSkeleton_Finger_hpp
#define Unicorn_InternalTools_RemoteSkeleton_Finger_hpp

#include "Pose.hpp"

namespace Unicorn::InternalTools::RemoteSkeleton
{
	struct Finger
	{
		Pose Cmc;
		Pose Mcp;
		Pose Pip;
		Pose Dip;
		Pose Tip;
	};

	static_assert
	(
		std::is_standard_layout<Finger>::value and
		sizeof(Finger) ==
			5*sizeof(Pose)
	);
}

#endif
