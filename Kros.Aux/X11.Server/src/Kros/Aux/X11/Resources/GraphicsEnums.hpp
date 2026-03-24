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

#ifndef Kros_Aux_X11_GraphicsEnums_hpp
#define Kros_Aux_X11_GraphicsEnums_hpp

#include "Fontable.hpp"

namespace Kros::Aux::X11
{
	enum class GraphicsFunction
	{
		Clear			= 0,
		And				= 1,
		AndReverse		= 2,
		Copy			= 3,
		AndInverted		= 4,
		Noop			= 5,
		Xor				= 6,
		Or				= 7,
		Nor				= 8,
		Equivalent		= 9,
		Invert			= 10,
		OrReverse		= 11,
		CopyInverted	= 12,
		OrInverted		= 13,
		Nand			= 14,
		Set				= 15,
	};

	enum class LineStyle
	{
		Solid		= 0,
		OnOffDash	= 1,
		DoubleDash	= 2,
	};

	enum class CapStyle
	{
		NotLast		= 0,
		Butt		= 1,
		Round		= 2,
		Projecting	= 3,
	};

	enum class JoinStyle
	{
		Miter		= 0,
		Round		= 1,
		Bevel		= 2,
	};

	enum class FillStyle
	{
		Solid			= 0,
		Tiled			= 1,
		Stippled		= 2,
		OpaqueStippled	= 3,
	};

	enum class FillRule
	{
		EvenOdd		= 0,
		Winding		= 1,
	};

	enum class ArcFillMode
	{
		Chord		= 0,
		PieSlice	= 1,
	};

	enum class SubwindowMode
	{
		ClipByChildren		= 0,
		IncludeInferiors	= 1,
	};
}

#endif
