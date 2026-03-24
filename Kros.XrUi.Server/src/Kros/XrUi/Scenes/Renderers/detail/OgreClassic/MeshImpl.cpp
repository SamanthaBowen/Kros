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

#include "MeshImpl.hpp"

#include <OgreSubMesh.h>

#include "../../OgreClassicRenderer.hpp"
#include "Bounds.hpp"
#include "MaterialImpl.hpp"
#include "TopologyImpl.hpp"
#include "VertexBufferImpl.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Scenes::detail;

OgreClassic::MeshImpl::MeshImpl(OgreClassicRenderer* renderer, shared_ptr<Ogre::Mesh> mesh) :
	Renderer(renderer),
	Mesh(move(mesh))
{
}

bool OgreClassic::MeshImpl::GetIsDynamic()
{
	return true;
}

namespace
{
	void ClearAllSubMeshes(Ogre::Mesh* ogre)
	{
		const size_t n = ogre->getNumSubMeshes();

		for (size_t i = 0; i < n; ++i)
			ogre->destroySubMesh((n - 1) - i);
	}

	void AddSubmesh(Submesh submesh);
}

void OgreClassic::MeshImpl::Set(struct Mesh value)
{
	ClearAllSubMeshes(Mesh.get());
	//Bounds = OgreClassic::Bounds::Zero;
	Bounds = OgreClassic::Bounds::Infinity;

	for (auto& submesh : value.Submeshes)
		AddSubmesh(move(submesh));
}

void OgreClassic::MeshImpl::AddSubmesh(Submesh submesh)
{
	auto ogre = Mesh->createSubMesh();
	auto topologyImpl = Renderer->GetImpl(move(submesh.GetTopology()));
	auto vertexBuffers = submesh.GetVertexBuffers();

	// TODO: MaterialHandle?
	if (auto material = move(submesh.GetMaterial()))
		ogre->setMaterial(Renderer->GetImpl(move(material))->Material);
	else
		ogre->setMaterial(nullptr);

	ogre->useSharedVertices = false;
	ogre->operationType = topologyImpl->Type;

	vector<const OgreClassic::VertexBufferImpl*> vertexBufferImpls;

	// OGRE seems to take ownership, so we don't need to delete the vertex data ourselves later.
	ogre->vertexData = new Ogre::VertexData();

	auto& ogreVertexDeclaration = ogre->vertexData->vertexDeclaration;

	if (auto topologyIndexes = dynamic_pointer_cast<OgreClassic::IndexTopologyImpl>(topologyImpl))
	{
		ogre->indexData->indexBuffer = move(topologyIndexes->Buffer);
		ogre->indexData->indexCount = ogre->indexData->indexBuffer->getNumIndexes();
		ogre->indexData->indexStart = 0;

		for (auto& vertexBuffer : vertexBuffers)
			vertexBufferImpls.push_back(Renderer->GetImpl(move(vertexBuffer)).get());
	}
	else if (auto topologyVertexes = dynamic_pointer_cast<OgreClassic::VertexTopologyImpl>(topologyImpl))
	{
		if (vertexBuffers.size() > 0)
			throw logic_error("Combined vertex topology and vertex buffers not supported.");

		vertexBufferImpls.push_back(&(topologyVertexes->VertexBuffer));
	}
	else
		throw logic_error("Invalid Topology");

	optional<OgreClassic::Bounds> bounds;

	for (size_t i = 0; i < vertexBuffers.size(); ++i)
	{
		for (const auto& e : vertexBufferImpls[i]->Elements)
			ogreVertexDeclaration->addElement(i, e.Offset, e.Type, e.Semantic);

		ogre->vertexData->vertexBufferBinding->setBinding(i, vertexBufferImpls[i]->Buffer);

		if (vertexBufferImpls[i]->Bounds)
			bounds = vertexBufferImpls[i]->Bounds;
	}

	Bounds.Merge(bounds.value_or(OgreClassic::Bounds::Infinity));

	Mesh->_setBounds(Bounds.Box);
	Mesh->_setBoundingSphereRadius(Bounds.Radius);
}
