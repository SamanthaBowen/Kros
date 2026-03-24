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

#ifndef Kros_Aux_X11_Version_hpp
#define Kros_Aux_X11_Version_hpp

#include <cstdint>

namespace Kros
{
namespace Aux
{
namespace X11
{
	template <typename Mj, typename Mn>
	struct Version
	{
		Mj Major;
		Mn Minor;
	};

	// X11 Server version is almost always 11.0.
	using Version2s = Version<uint16_t, uint16_t>;

	using Version2i = Version<uint32_t, uint32_t>;
}
}
}

#endif
