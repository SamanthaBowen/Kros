#ifndef Kros_XrUi_Scenes_Meshes_Mesh_hpp
#define Kros_XrUi_Scenes_Meshes_Mesh_hpp

#include "Submesh.hpp"

namespace Kros::XrUi::Scenes
{
	struct Mesh
	{
		std::vector<Submesh> Submeshes;
	};
}

#endif
