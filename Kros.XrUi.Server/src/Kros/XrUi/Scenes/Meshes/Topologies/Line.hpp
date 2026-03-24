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

#ifndef Kros_XrUi_Scenes_Meshes_Topologies_Line_hpp
#define Kros_XrUi_Scenes_Meshes_Topologies_Line_hpp

#include <array>

namespace Kros::XrUi::Scenes
{
	template <typename P>
	struct Line
	{
		using Point = P;

		std::array<P, 2> Points;

		constexpr Line<P> Inverted() const;
	};

	template <typename P>
	inline constexpr Line<P> Line<P>::Inverted() const
	{
		return { std::get<1>(Points), std::get<0>(Points) };
	}
}

#endif
