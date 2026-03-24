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

#ifndef Kros_InternalTools_RemoteSkeleton_Arm_hpp
#define Kros_InternalTools_RemoteSkeleton_Arm_hpp

#include "bool64.hpp"
#include "Pose.hpp"
#include "Hand.hpp"

namespace Kros::InternalTools::RemoteSkeleton
{
	struct Arm
	{
		Pose Elbow;
		Pose Wrist;
		Hand Hand_;
		bool64 IsValid;

		Arm();
	};

	static_assert
	(
		std::is_standard_layout<Arm>::value and
		sizeof(Arm) ==
			sizeof(Pose) +
			sizeof(Pose) +
			sizeof(Hand) +
			sizeof(uint64_t)
	);

	inline Arm::Arm() :
		IsValid(false)
	{
	}
}

#endif
