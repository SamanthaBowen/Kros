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
