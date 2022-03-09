#ifndef Kros_XrUi_Scenes_Meshes_Submesh_hpp
#define Kros_XrUi_Scenes_Meshes_Submesh_hpp

#include <Kros/Utils/Poly/poly_any.hpp>

#include "Kros/XrUi/Scenes/Materials/MaterialHandle.hpp"

#include "VertexBufferHandle.hpp"
#include "Topologies/TopologyHandle.hpp"

namespace Kros::XrUi::Scenes
{
	class Submesh
	{
		public:
			Submesh(MaterialHandle material, TopologyHandle topology);
			Submesh(MaterialHandle material, TopologyHandle topology, VertexBufferHandle vertexBuffer);
			Submesh(MaterialHandle material, TopologyHandle topology, std::vector<VertexBufferHandle> vertexBuffers);

			template <typename... VBH>
			Submesh(MaterialHandle material, TopologyHandle topology, VBH &&... vertexBuffers);

			MaterialHandle GetMaterial() const;
			TopologyHandle GetTopology() const;
			const std::vector<VertexBufferHandle>& GetVertexBuffers() const;
		private:
			MaterialHandle mMaterial;
			TopologyHandle mTopology;
			std::vector<VertexBufferHandle> mVertexBuffers;
	};

	template <typename... VBH>
	inline Submesh::Submesh(MaterialHandle material, TopologyHandle topology, VBH &&... vertexBuffers) :
		Submesh(std::move(material), std::move(topology), std::vector<VertexBufferHandle>({ std::forward<VBH>(vertexBuffers)... }))
	{
	}
}

#endif
