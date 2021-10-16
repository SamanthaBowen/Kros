#ifndef Kros_XrUi_Scenes_Prefabs_FrontlessInsideOutCube_hpp
#define Kros_XrUi_Scenes_Prefabs_FrontlessInsideOutCube_hpp

#include "../Elements/StructBuffer.hpp"
#include "../Meshes/Topologies/Topology.hpp"
#include "../Meshes/Topologies/VertexIndex.hpp"

#include "VertexWithNormal.hpp"

namespace Kros::XrUi::Scenes::Prefabs
{
	namespace FrontlessInsideOutCube
	{
		inline const std::array<VertexWithNormal, 20> VertexesWithNormal =
			{
				// X- Face
				VertexWithNormal { { -.5, -.5, -.5 }, { -1,  0,  0 } },
				VertexWithNormal { { -.5, -.5,  .5 }, { -1,  0,  0 } },
				VertexWithNormal { { -.5,  .5,  .5 }, { -1,  0,  0 } },
				VertexWithNormal { { -.5,  .5, -.5 }, { -1,  0,  0 } },
				// X+ Face
				VertexWithNormal { {  .5, -.5, -.5 }, {  1,  0,  0 } },
				VertexWithNormal { {  .5,  .5, -.5 }, {  1,  0,  0 } },
				VertexWithNormal { {  .5,  .5,  .5 }, {  1,  0,  0 } },
				VertexWithNormal { {  .5, -.5,  .5 }, {  1,  0,  0 } },
				// Y- Face
				VertexWithNormal { { -.5, -.5, -.5 }, {  0, -1,  0 } },
				VertexWithNormal { {  .5, -.5, -.5 }, {  0, -1,  0 } },
				VertexWithNormal { {  .5, -.5,  .5 }, {  0, -1,  0 } },
				VertexWithNormal { { -.5, -.5,  .5 }, {  0, -1,  0 } },
				// Y+ Face
				VertexWithNormal { { -.5,  .5, -.5 }, {  0,  1,  0 } },
				VertexWithNormal { { -.5,  .5,  .5 }, {  0,  1,  0 } },
				VertexWithNormal { {  .5,  .5,  .5 }, {  0,  1,  0 } },
				VertexWithNormal { {  .5,  .5, -.5 }, {  0,  1,  0 } },
				// Z- Face
				VertexWithNormal { { -.5, -.5, -.5 }, {  0,  0, -1 } },
				VertexWithNormal { { -.5,  .5, -.5 }, {  0,  0, -1 } },
				VertexWithNormal { {  .5,  .5, -.5 }, {  0,  0, -1 } },
				VertexWithNormal { {  .5, -.5, -.5 }, {  0,  0, -1 } },
			};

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
			};
	}
}

#endif
