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

#ifndef Kros_Aux_X11_Protocol_Xkb_MinorOpcode_hpp
#define Kros_Aux_X11_Protocol_Xkb_MinorOpcode_hpp

#include <string>

namespace Kros::Aux::X11::Protocol::Xkb
{
	enum class MinorOpcode :
		uint8_t
	{
		UseExtension	= 0,
		SelectEvents	= 1,
		// Opcode 2 is skipped.
		Bell			= 3,
		GetState		= 4,
		LatchLockState	= 5,
		GetControls		= 6,
		SetControls		= 7,
		// TODO: Finish
	};

	std::string to_string(MinorOpcode obj);
}

#endif
