#include "OgreClassicTopologyImpl.hpp"

#include <OgreHardwareBufferManager.h>

#include "OgreClassicInterop.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

OgreClassicTopologyImpl::OgreClassicTopologyImpl(TopologyType type) :
	Type(ToOgre(type))
{
}

OgreClassicIndexTopologyImpl::OgreClassicIndexTopologyImpl(Topology topology) :
	OgreClassicTopologyImpl(topology.GetType())
{
	auto&& pointBuffer = move(topology).GetPointBuffer();
	const ScalarFormat indexFormat = get<ScalarFormat>(get<StructFormat>(pointBuffer.GetElementFormat()).GetFields().at(0).Format);

	Ogre::HardwareIndexBuffer::IndexType indexType;

	switch (indexFormat)
	{
		case ScalarFormat::UInt16:
			indexType = Ogre::HardwareIndexBuffer::IndexType::IT_16BIT;
			break;
		case ScalarFormat::UInt32:
			indexType = Ogre::HardwareIndexBuffer::IndexType::IT_32BIT;
			break;
		default:
			throw logic_error("Vertex index type not supported.");
	}

	Buffer =
		Ogre::HardwareBufferManager::getSingleton().createIndexBuffer
		(
			indexType,
			pointBuffer.GetElementCount(),
			Ogre::HardwareBufferUsage::HBU_GPU_ONLY
		);

	Buffer->writeData(0, pointBuffer.GetSize(), pointBuffer.GetData(), true);
}

OgreClassicVertexTopologyImpl::OgreClassicVertexTopologyImpl(Topology topology) :
	OgreClassicTopologyImpl(topology.GetType()),
	VertexBuffer(move(topology).GetPointBuffer())
{
}
