/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_InternalTools_RemoteSkeleton_Hand_hpp
#define Kros_InternalTools_RemoteSkeleton_Hand_hpp

#include "Pose.hpp"
#include "Thumb.hpp"
#include "Finger.hpp"

namespace Kros::InternalTools::RemoteSkeleton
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
