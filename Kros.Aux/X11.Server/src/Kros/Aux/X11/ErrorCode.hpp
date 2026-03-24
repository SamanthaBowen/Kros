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

#ifndef Kros_Aux_X11_ErrorCode_hpp
#define Kros_Aux_X11_ErrorCode_hpp

namespace Kros
{
namespace Aux
{
namespace X11
{
	// TODO: Move to Protocol?
	enum class ErrorCode :
		uint8_t
	{
		Success				=  0,
		BadRequest			=  1,
		BadValue			=  2,
		BadWindow			=  3,
		BadPixmap			=  4,
		BadAtom				=  5,
		BadCursor			=  6,
		BadFont				=  7,
		BadMatch			=  8,
		BadDrawable			=  9,
		BadAccess			= 10,
		BadAlloc			= 11,
		BadColor			= 12,
		BadGc				= 13,
		BadIdChoice			= 14,
		BadName				= 15,
		BadLength			= 16,
		BadImplementation	= 17,
	};

	inline constexpr ErrorCode FirstExtensionErrorCode = ErrorCode(128);
}
}
}

#endif
