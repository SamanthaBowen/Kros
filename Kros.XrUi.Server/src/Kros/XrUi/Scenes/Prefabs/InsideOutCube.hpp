#ifndef Kros_XrUi_Scenes_Prefabs_InsideOutCube_hpp
#define Kros_XrUi_Scenes_Prefabs_InsideOutCube_hpp

#include "Cube.hpp"

namespace Kros::XrUi::Scenes::Prefabs
{
	namespace InsideOutCube
	{
		inline const std::array<VertexWithNormal, 24>& VertexesWithNormal =
			Cube::VertexesWithNormal;

		inline const std::array<Triangle<VertexIndex16>, 12> Topology =
			{
				// X- Face
				Triangle<VertexIndex16> { 0, 1, 2 }.Inverted(),
				Triangle<VertexIndex16> { 2, 3, 0 }.Inverted(),
				// X+ Face
				Triangle<VertexIndex16> { 4, 5, 6 }.Inverted(),
				Triangle<VertexIndex16> { 6, 7, 4 }.Inverted(),
				// Y- Face
				Triangle<VertexIndex16> { 8, 9, 10 }.Inverted(),
				Triangle<VertexIndex16> { 10, 11, 8 }.Inverted(),
				// Y+ Face
				Triangle<VertexIndex16> { 12, 13, 14 }.Inverted(),
				Triangle<VertexIndex16> { 14, 15, 12 }.Inverted(),
				// Z- Face
				Triangle<VertexIndex16> { 16, 17, 18 }.Inverted(),
				Triangle<VertexIndex16> { 18, 19, 16 }.Inverted(),
				// Z+ Face
				Triangle<VertexIndex16> { 20, 21, 22 }.Inverted(),
				Triangle<VertexIndex16> { 22, 23, 20 }.Inverted(),
			};
	}
}

#endif
