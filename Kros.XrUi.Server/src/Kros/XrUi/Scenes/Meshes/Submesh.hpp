#ifndef Kros_XrUi_Scenes_Meshes_Submesh_hpp
#define Kros_XrUi_Scenes_Meshes_Submesh_hpp

#include <Kros/Utils/Poly/poly_any.hpp>

#include "Kros/XrUi/Scenes/Materials/Material.hpp"

#include "VertexBufferHandle.hpp"
#include "Topologies/TopologyHandle.hpp"

namespace Kros::XrUi::Scenes
{
	class Submesh
	{
		public:
			Submesh(Utils::poly_any<Material> material, TopologyHandle topology);
			Submesh(Utils::poly_any<Material> material, TopologyHandle topology, VertexBufferHandle vertexBuffer);
			Submesh(Utils::poly_any<Material> material, TopologyHandle topology, std::vector<VertexBufferHandle> vertexBuffers);

			template <typename... VBH>
			Submesh(Utils::poly_any<Material> material, TopologyHandle topology, VBH &&... vertexBuffers);

			Utils::poly_any<Material> GetMaterial() const;
			TopologyHandle GetTopology() const;
			const std::vector<VertexBufferHandle>& GetVertexBuffers() const;
		private:
			Utils::poly_any<Material> mMaterial;
			TopologyHandle mTopology;
			std::vector<VertexBufferHandle> mVertexBuffers;
	};

	template <typename... VBH>
	inline Submesh::Submesh(Utils::poly_any<Material> material, TopologyHandle topology, VBH &&... vertexBuffers) :
		Submesh(std::move(material), std::move(topology), std::vector<VertexBufferHandle>({ std::forward<VBH>(vertexBuffers)... }))
	{
	}
}

#endif
