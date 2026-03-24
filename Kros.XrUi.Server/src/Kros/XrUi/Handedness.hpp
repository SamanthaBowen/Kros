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

#ifndef Kros_XrUi_Handedness_hpp
#define Kros_XrUi_Handedness_hpp

namespace Kros::XrUi
{
	//! \brief The hand preference of the user, device, or whatever.
	enum class Handedness
	{
		None        = 0, //!< No preference exists or preference is unspecified.
		LeftHanded  = 1, //!< Left hand is preferred.
		RightHanded = 2, //!< Right hand is preferred.
	};
}

#endif
