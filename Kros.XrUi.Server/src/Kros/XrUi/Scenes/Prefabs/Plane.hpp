#ifndef Kros_XrUi_Scenes_Prefabs_Plane_hpp
#define Kros_XrUi_Scenes_Prefabs_Plane_hpp

#include "../Elements/StructBuffer.hpp"
#include "../Meshes/Topologies/Triangle.hpp"
#include "../Meshes/Topologies/VertexIndex.hpp"

#include "VertexWithNormal.hpp"

namespace Kros::XrUi::Scenes::Prefabs
{
	namespace Plane
	{
		inline const std::array<VertexWithNormal, 24> VertexesWithNormal =
			{
				// Z- Face
				VertexWithNormal { { -.5, -.5, 0 }, {  0,  0, -1 } },
				VertexWithNormal { { -.5,  .5, 0 }, {  0,  0, -1 } },
				VertexWithNormal { {  .5,  .5, 0 }, {  0,  0, -1 } },
				VertexWithNormal { {  .5, -.5, 0 }, {  0,  0, -1 } },
				// Z+ Face
				VertexWithNormal { { -.5, -.5,  0 }, {  0,  0,  1 } },
				VertexWithNormal { {  .5, -.5,  0 }, {  0,  0,  1 } },
				VertexWithNormal { {  .5,  .5,  0 }, {  0,  0,  1 } },
				VertexWithNormal { { -.5,  .5,  0 }, {  0,  0,  1 } },
			};

		inline const std::array<Triangle<VertexIndex16>, 12> Topology =
			{
				// Z- Face
				Triangle<VertexIndex16> { 0, 1, 2 },
				Triangle<VertexIndex16> { 2, 3, 0 },
				// Z+ Face
				Triangle<VertexIndex16> { 4, 5, 6 },
				Triangle<VertexIndex16> { 6, 7, 4 },
			};
	}
}

#endif
