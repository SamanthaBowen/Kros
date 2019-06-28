#ifndef Unicorn_InternalTools_RemoteSkeleton_Finger_hpp
#define Unicorn_InternalTools_RemoteSkeleton_Finger_hpp

#include <Unicorn/Utils/Math/Pose.hpp>

namespace Unicorn::InternalTools::RemoteSkeleton
{
	struct Finger
	{
		Unicorn::Utils::Math::Pose Cmc;
		Unicorn::Utils::Math::Pose Mcp;
		Unicorn::Utils::Math::Pose Pip;
		Unicorn::Utils::Math::Pose Dip;
		Unicorn::Utils::Math::Pose Tip;
	};

	static_assert
	(
		std::is_standard_layout_v<Finger> and
		sizeof(Finger) ==
			5*sizeof(Unicorn::Utils::Math::Pose)
	);
}

#endif
