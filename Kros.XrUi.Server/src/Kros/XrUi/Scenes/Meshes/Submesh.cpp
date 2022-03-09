#include "Submesh.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;
using namespace Kros::XrUi::Scenes;

Submesh::Submesh(MaterialHandle material, TopologyHandle topology) :
	mMaterial(move(material)),
	mTopology(move(topology))
{
}

Submesh::Submesh(MaterialHandle material, TopologyHandle topology, VertexBufferHandle vertexBuffer) :
	mMaterial(move(material)),
	mTopology(move(topology)),
	mVertexBuffers({ move(vertexBuffer) })
{
}

Submesh::Submesh(MaterialHandle material, TopologyHandle topology, vector<VertexBufferHandle> vertexBuffers) :
	mMaterial(move(material)),
	mTopology(move(topology)),
	mVertexBuffers(move(vertexBuffers))
{
}

MaterialHandle Submesh::GetMaterial() const
{
	return mMaterial;
}

TopologyHandle Submesh::GetTopology() const
{
	return mTopology;
}

const vector<VertexBufferHandle>& Submesh::GetVertexBuffers() const
{
	return mVertexBuffers;
}
