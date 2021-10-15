#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassicTopologyImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassicTopologyImpl_hpp

#include <variant>
#include <OgreHardwareIndexBuffer.h>

#include "Kros/XrUi/Scenes/Meshes/Topology.hpp"

#include "OgreClassicVertexBufferImpl.hpp"

namespace Kros::XrUi::Scenes::detail
{
	struct OgreClassicTopologyImpl
	{
		virtual ~OgreClassicTopologyImpl() = default;
	};

	struct OgreClassicIndexTopologyImpl :
		public OgreClassicTopologyImpl
	{
		std::shared_ptr<Ogre::HardwareIndexBuffer> Buffer;

		OgreClassicIndexTopologyImpl(Topology topology);
	};

	struct OgreClassicVertexTopologyImpl :
		public OgreClassicTopologyImpl
	{
		OgreClassicVertexBufferImpl VertexBuffer;

		OgreClassicVertexTopologyImpl(Topology topology);
	};
}

#endif
