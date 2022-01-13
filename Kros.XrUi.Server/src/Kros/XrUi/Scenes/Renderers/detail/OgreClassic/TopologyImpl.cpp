#include "TopologyImpl.hpp"

#include <OgreHardwareBufferManager.h>

#include "Interop.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

OgreClassic::TopologyImpl::TopologyImpl(TopologyType type) :
	Type(ToOgre(type))
{
}

OgreClassic::IndexTopologyImpl::IndexTopologyImpl(Topology topology) :
	OgreClassic::TopologyImpl(topology.GetType())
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

OgreClassic::VertexTopologyImpl::VertexTopologyImpl(Topology topology) :
	OgreClassic::TopologyImpl(topology.GetType()),
	VertexBuffer(move(topology).GetPointBuffer())
{
}
