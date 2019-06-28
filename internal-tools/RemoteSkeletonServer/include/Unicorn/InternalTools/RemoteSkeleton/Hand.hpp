#ifndef Unicorn_InternalTools_RemoteSkeleton_Hand_hpp
#define Unicorn_InternalTools_RemoteSkeleton_Hand_hpp

#include "Pose.hpp"
#include "Thumb.hpp"
#include "Finger.hpp"

namespace Unicorn::InternalTools::RemoteSkeleton
{
	struct Hand
	{
		Pose Palm;

		Thumb Thumb_;
		Finger FirstFinger;
		Finger SecondFinger;
		Finger ThirdFinger;
		Finger ForthFinger;
	};

	static_assert
	(
		std::is_standard_layout<Hand>::value and
		sizeof(Hand) ==
			sizeof(Pose) +
			sizeof(Thumb) +
			4*sizeof(Finger)
	);
}

#endif
