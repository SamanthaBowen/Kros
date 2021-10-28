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
	return handle.mOgre;
}

shared_ptr<void> Renderer::GetImplVoid(TopologyHandle handle)
{
	return handle.mImpl;
}

shared_ptr<void> Renderer::GetImplVoid(VertexBufferHandle handle)
{
	return handle.mImpl;
}

TopologyHandle Renderer::MakeTopologyImpl(shared_ptr<void> impl)
{
	return TopologyHandle(move(impl));
}

VertexBufferHandle Renderer::MakeVertexBufferImpl(shared_ptr<void> impl)
{
	return VertexBufferHandle(move(impl));
}
