#ifndef Kros_XrUi_Scenes_Prefabs_Cube_hpp
#define Kros_XrUi_Scenes_Prefabs_Cube_hpp

#include "../Elements/StructBuffer.hpp"
#include "../Meshes/Topologies/Topology.hpp"
#include "../Meshes/Topologies/VertexIndex.hpp"

#include "VertexWithNormal.hpp"

namespace Kros::XrUi::Scenes::Prefabs
{
	namespace Cube
	{
		inline const std::array<VertexWithNormal, 24> VertexesWithNormal =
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
				// Z+ Face
				VertexWithNormal { { -.5, -.5,  .5 }, {  0,  0,  1 } },
				VertexWithNormal { {  .5, -.5,  .5 }, {  0,  0,  1 } },
				VertexWithNormal { {  .5,  .5,  .5 }, {  0,  0,  1 } },
				VertexWithNormal { { -.5,  .5,  .5 }, {  0,  0,  1 } },
			};

		inline const std::array<Triangle<VertexIndex16>, 12> Topology =
			{
				// X- Face
				Triangle<VertexIndex16> { 0, 1, 2 },
				Triangle<VertexIndex16> { 2, 3, 0 },
				// X+ Face
				Triangle<VertexIndex16> { 4, 5, 6 },
				Triangle<VertexIndex16> { 6, 7, 4 },
				// Y- Face
				Triangle<VertexIndex16> { 8, 9, 10 },
				Triangle<VertexIndex16> { 10, 11, 8 },
				// Y+ Face
				Triangle<VertexIndex16> { 12, 13, 14 },
				Triangle<VertexIndex16> { 14, 15, 12 },
				// Z- Face
				Triangle<VertexIndex16> { 16, 17, 18 },
				Triangle<VertexIndex16> { 18, 19, 16 },
				// Z+ Face
				Triangle<VertexIndex16> { 20, 21, 22 },
				Triangle<VertexIndex16> { 22, 23, 20 },
			};
	}
}

#endif
