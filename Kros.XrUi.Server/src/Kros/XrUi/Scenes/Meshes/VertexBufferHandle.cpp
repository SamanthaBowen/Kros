#include "VertexBufferHandle.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

VertexBufferHandle::VertexBufferHandle(shared_ptr<VertexBufferImpl> impl) :
	mImpl(move(impl))
{
}

VertexBufferHandle::operator bool() const
{
	return bool(mImpl);
}

void VertexBufferHandle::assign(std::nullptr_t rhs)
{
	mImpl = rhs;
}

size_t VertexBufferHandle::hash_code() const
{
	return hash<shared_ptr<VertexBufferImpl>>()(mImpl);
}
