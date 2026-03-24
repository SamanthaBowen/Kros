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

#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_TopologyImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_TopologyImpl_hpp

#include <OgreHardwareIndexBuffer.h>
#include <OgreRenderOperation.h>

#include "Kros/XrUi/Scenes/Meshes/Topologies/Topology.hpp"

#include "VertexBufferImpl.hpp"

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	struct TopologyImpl
	{
		Ogre::RenderOperation::OperationType Type;

		TopologyImpl(TopologyType type);

		virtual ~TopologyImpl() = default;
	};

	struct IndexTopologyImpl :
		public TopologyImpl
	{
		std::shared_ptr<Ogre::HardwareIndexBuffer> Buffer;

		IndexTopologyImpl(Topology topology);
	};

	struct VertexTopologyImpl :
		public TopologyImpl
	{
		VertexBufferImpl VertexBuffer;

		VertexTopologyImpl(Topology topology);
	};
}

#endif
