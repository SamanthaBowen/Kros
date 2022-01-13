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
