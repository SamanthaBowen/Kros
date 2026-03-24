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

#ifndef Kros_Aux_Media_Video_Optics_Projection_hpp
#define Kros_Aux_Media_Video_Optics_Projection_hpp

namespace Kros::Aux::Media::Video::Optics
{
	//! \brief Represents a mapping between normalized image coordinates and the angle of projection.
	enum class Projection
	{
		Rectilinear,	//!< r = f*tan(θ)
		Stereographic,
		Equidistance,	//!< r = f*θ
		Equisolid,
		Orthographic,
	};
}

#endif
