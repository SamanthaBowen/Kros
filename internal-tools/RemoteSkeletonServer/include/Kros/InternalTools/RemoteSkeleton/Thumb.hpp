#ifndef Kros_InternalTools_RemoteSkeleton_Thumb_hpp
#define Kros_InternalTools_RemoteSkeleton_Thumb_hpp

#include "Pose.hpp"

namespace Kros::InternalTools::RemoteSkeleton
{
	struct Thumb
	{
		Pose Cmc;
		Pose Mcp;
		Pose Ip;
		Pose Tip;
	};

	static_assert
	(
		std::is_standard_layout<Thumb>::value and
		sizeof(Thumb) ==
			4*sizeof(Pose)
	);
}

#endif
