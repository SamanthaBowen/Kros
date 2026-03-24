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
