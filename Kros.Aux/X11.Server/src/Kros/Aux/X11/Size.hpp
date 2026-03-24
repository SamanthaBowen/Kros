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

#ifndef Unicorn_Aux_X11_Size_hpp
#define Unicorn_Aux_X11_Size_hpp

#include <cstdint>

namespace Unicorn::Aux::X11
{
	/*
		X11 Format
			x CARD16
			y CARD16
	*/
	struct Size
	{
		uint16_t Width;
		uint16_t Height;

		Size();
		constexpr Size(uint16_t width, uint16_t height);
	};

	inline Size::Size() :
		Width(),
		Height()
	{
	}

	inline constexpr Size::Size(uint16_t width, uint16_t height) :
		Width(width),
		Height(height)
	{
	}
}

#endif
