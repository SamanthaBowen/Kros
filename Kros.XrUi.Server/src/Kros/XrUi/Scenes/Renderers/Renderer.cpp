#include "Renderer.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

unique_ptr<Renderer> Renderer::sInstance;

Renderer* Renderer::GetInstance()
{
	return sInstance.get();
}

void Renderer::SetInstance(unique_ptr<Renderer> instance)
{
	sInstance = move(instance);
}

shared_ptr<void> Renderer::GetImplVoid(ImageHandle handle)
{
	return move(handle.mOgre);
}

shared_ptr<MaterialImpl> Renderer::GetImpl(MaterialHandle handle)
{
	return move(handle.mImpl);
}

shared_ptr<void> Renderer::GetImpl(TopologyHandle handle)
{
	return move(handle.mImpl);
}

shared_ptr<VertexBufferImpl> Renderer::GetImpl(VertexBufferHandle handle)
{
	return move(handle.mImpl);
}

shared_ptr<ShaderImpl> Renderer::GetImpl(ShaderHandle handle)
{
	return move(handle.mImpl);
}

shared_ptr<GraphicsProgramImpl> Renderer::GetImpl(GraphicsProgramHandle handle)
{
	return move(handle.mImpl);
}

NodeImpl* Renderer::GetImpl(Node* node)
{
	return node->mImpl.get();
}

TopologyHandle Renderer::MakeTopologyImpl(shared_ptr<void> impl)
{
	return TopologyHandle(move(impl));
}

VertexBufferHandle Renderer::MakeVertexBuffer(StructBuffer vertexBuffer)
{
	return MakeVertexBufferImpl(move(vertexBuffer));
}

MaterialHandle Renderer::MakeMaterial(const Material& material)
{
	return MakeMaterialImpl(material);
}

MeshHandle Renderer::MakeMesh(Mesh mesh)
{
	return MakeMeshImpl(move(mesh));
}

DynamicMeshHandle Renderer::MakeDynamicMesh()
{
	return DynamicMeshHandle(MakeDynamicMeshImpl());
}

ShaderHandle Renderer::MakeShader(GlslShader shader)
{
	return MakeShaderImpl(move(shader));
}

GraphicsProgramHandle Renderer::MakeGraphicsProgram(GraphicsProgram graphicsProgram)
{
	return MakeGraphicsProgramImpl(move(graphicsProgram));
}
