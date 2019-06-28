#ifndef Unicorn_InternalTools_RemoteSkeleton_Hand_hpp
#define Unicorn_InternalTools_RemoteSkeleton_Hand_hpp

#include <Unicorn/Utils/Math/Pose.hpp>

#include "Thumb.hpp"
#include "Finger.hpp"

namespace Unicorn::InternalTools::RemoteSkeleton
{
	struct Hand
	{
		Unicorn::Utils::Math::Pose Palm;

		Thumb Thumb_;
		Finger FirstFinger;
		Finger SecondFinger;
		Finger ThirdFinger;
		Finger ForthFinger;
	};

	static_assert
	(
		std::is_standard_layout_v<Hand> and
		sizeof(Hand) ==
			sizeof(Unicorn::Utils::Math::Pose) +
			sizeof(Thumb) +
			4*sizeof(Finger)
	);
}

#endif
