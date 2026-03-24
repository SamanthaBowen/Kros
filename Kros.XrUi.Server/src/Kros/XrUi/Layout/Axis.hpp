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

#ifndef Kros_XrUi_Layout_Axis_hpp
#define Kros_XrUi_Layout_Axis_hpp

#include <cstdint>

namespace Kros::XrUi::Layout
{
	// TODO: Obsolete, merge with Styling.

	//! \brief The axis used by Direction.
	enum class Axis :
		uint8_t
	{
		LogicalPrimary,		//!< The axis along which content is first placed (left to right for English text).
		LogicalSecondary,	//!< The axis along which content arrays are placed (top to bottom for English text).
		LogicalTertiary,	//!< The axis from front to back (equivalent to negative Z).
		X,					//!< The physical/visual X axis.
		Y,					//!< The physical/visual Y axis.
		Z					//!< The physical/visual Z axis.
	};

	inline constexpr Axis GetComplimentaryAxis(Axis axis)
	{
		switch (axis)
		{
			case Axis::LogicalPrimary:
				return Axis::LogicalSecondary;
			case Axis::LogicalSecondary:
				return Axis::LogicalPrimary;
			case Axis::X:
				return Axis::Y;
			case Axis::Y:
				return Axis::X;
			case Axis::LogicalTertiary:
			case Axis::Z:
				throw std::logic_error("The Logical Tertiary axis and Z axis has no complimentary axis.");
		}
	}
}

#endif
