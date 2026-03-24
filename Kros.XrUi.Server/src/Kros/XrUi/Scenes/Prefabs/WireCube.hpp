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

#ifndef Kros_XrUi_Scenes_Prefabs_WireCube_hpp
#define Kros_XrUi_Scenes_Prefabs_WireCube_hpp

#include "../Meshes/Topologies/Line.hpp"

#include "Cube.hpp"

namespace Kros::XrUi::Scenes::Prefabs
{
	namespace WireCube
	{
		inline const std::array<VertexWithNormal, 24>& VertexesWithNormal = Cube::VertexesWithNormal;

		inline const std::array<Line<VertexIndex16>, 24> Topology =
			{
				// X- Face
				Line<VertexIndex16> { 0, 1 }, Line<VertexIndex16> { 1, 2 },
				Line<VertexIndex16> { 2, 3 }, Line<VertexIndex16> { 3, 0 },
				// X+ Face
				Line<VertexIndex16> { 4, 5 }, Line<VertexIndex16> { 5, 6 },
				Line<VertexIndex16> { 6, 7 }, Line<VertexIndex16> { 7, 4 },
				// Y- Face
				Line<VertexIndex16> { 8, 9 }, Line<VertexIndex16> { 9, 10 },
				Line<VertexIndex16> { 10, 11 }, Line<VertexIndex16> { 11, 8 },
				// Y+ Face
				Line<VertexIndex16> { 12, 13 }, Line<VertexIndex16> { 13, 14 },
				Line<VertexIndex16> { 14, 15 }, Line<VertexIndex16> { 15, 12 },
				// Z- Face
				Line<VertexIndex16> { 16, 17 }, Line<VertexIndex16> { 17, 18 },
				Line<VertexIndex16> { 18, 19 }, Line<VertexIndex16> { 19, 16 },
				// Z+ Face
				Line<VertexIndex16> { 20, 21 }, Line<VertexIndex16> { 21, 22 },
				Line<VertexIndex16> { 22, 23 }, Line<VertexIndex16> { 23, 20 },
			};
	}
}

#endif
