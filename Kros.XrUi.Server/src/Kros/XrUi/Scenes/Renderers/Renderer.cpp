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

shared_ptr<void> Renderer::GetImpl(TopologyHandle handle)
{
	return move(handle.mImpl);
}

shared_ptr<void> Renderer::GetImpl(VertexBufferHandle handle)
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

TopologyHandle Renderer::MakeTopologyImpl(shared_ptr<void> impl)
{
	return TopologyHandle(move(impl));
}

VertexBufferHandle Renderer::MakeVertexBufferImpl(shared_ptr<void> impl)
{
	return VertexBufferHandle(move(impl));
}

ShaderHandle Renderer::MakeShader(GlslShader shader)
{
	return MakeShaderImpl(move(shader));
}

GraphicsProgramHandle Renderer::MakeGraphicsProgram(GraphicsProgram graphicsProgram)
{
	return MakeGraphicsProgramImpl(move(graphicsProgram));
}
