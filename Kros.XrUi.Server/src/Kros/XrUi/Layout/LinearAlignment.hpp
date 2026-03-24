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

#ifndef Kros_XrUi_Layout_LinearAlignment_hpp
#define Kros_XrUi_Layout_LinearAlignment_hpp

namespace Kros::XrUi::Layout
{
	// TODO: Obsolete, merge with Styling.

	//! \brief The position to align along a given axis.
	enum class LinearAlignment :
		int8_t
	{
		Start = -1,	//!< At the negative end or where the user would start reading.
		Center = 0,	//!< At the center.
		End = 1,	//!< At the positive end or where the user would stop reading.
	};
}

namespace boost
{
	namespace qvm
	{
		template <>
		struct is_scalar<Kros::XrUi::Layout::LinearAlignment> :
			public std::true_type
		{
		};
	}
}

#endif
