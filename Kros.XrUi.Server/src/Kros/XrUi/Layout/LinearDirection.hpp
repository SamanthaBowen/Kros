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

#ifndef Kros_XrUi_Layout_LinearDirection_hpp
#define Kros_XrUi_Layout_LinearDirection_hpp

namespace Kros::XrUi::Layout
{
	// TODO: Obsolete, merge with Styling.

	//! \brief The direction that content is placed.
	enum class LinearDirection :
		int8_t
	{
		Decreasing = -1,	//! \brief The X/Y/Z position increases as logical position increases.
		Increasing = 1,		//! \brief The X/Y/Z position decreases as logical position increases.
		Auto = 0,
	};
}

#endif
