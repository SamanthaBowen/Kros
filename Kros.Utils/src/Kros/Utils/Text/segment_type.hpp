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

#ifndef Kros_Utils_Text_segement_type_hpp
#define Kros_Utils_Text_segement_type_hpp

namespace Kros::Utils::Text
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief The type of text segments.
	*/
	enum class segment_type
	{
		CodeUnit = 0,	//!< Code Unit (smallest unit of text supported by the encoding)
		CodePoint = 1,	//!< Unicode Code Point
		Character = 2,	//!< Character (also called Grapheme Clusters), which sometimes consists of multiple Code Points.
		Line = 4,		//!< Line (separated by line breaks)
	};
}

#endif
