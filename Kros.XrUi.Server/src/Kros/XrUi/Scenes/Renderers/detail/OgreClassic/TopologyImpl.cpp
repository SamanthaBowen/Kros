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
