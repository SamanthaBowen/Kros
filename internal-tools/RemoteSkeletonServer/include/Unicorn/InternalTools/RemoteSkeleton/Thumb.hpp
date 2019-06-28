#ifndef Unicorn_InternalTools_RemoteSkeleton_Thumb_hpp
#define Unicorn_InternalTools_RemoteSkeleton_Thumb_hpp

#include <Unicorn/Utils/Math/Pose.hpp>

namespace Unicorn::InternalTools::RemoteSkeleton
{
	struct Thumb
	{
		Unicorn::Utils::Math::Pose Cmc;
		Unicorn::Utils::Math::Pose Mcp;
		Unicorn::Utils::Math::Pose Ip;
		Unicorn::Utils::Math::Pose Tip;
	};

	static_assert
	(
		std::is_standard_layout_v<Thumb> and
		sizeof(Thumb) ==
			4*sizeof(Unicorn::Utils::Math::Pose)
	);
}

#endif
