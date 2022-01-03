#include "MeshHandle.hpp"

#include <OgreMesh.h>

using namespace std;
using namespace Kros::XrUi::Scenes;

MeshHandle::MeshHandle(shared_ptr<MeshImpl> impl) :
	mImpl(move(impl))
{
}

namespace
{
	shared_ptr<MeshImpl>&& CheckedForDynamicUsage(shared_ptr<MeshImpl>&& impl)
	{
		if (impl->GetIsDynamic())
			return move(impl);
		else
			throw invalid_argument("Dyanmic Mesh Handle can't hold a non-dynamic mesh.");
	}
}

DynamicMeshHandle::DynamicMeshHandle(shared_ptr<MeshImpl> impl) :
	MeshHandle(move(impl))
{
}

MeshHandle::operator bool() const
{
	return bool(mImpl);
}

void MeshHandle::assign(std::nullptr_t rhs)
{
	mImpl = rhs;
}

size_t MeshHandle::hash_code() const
{
	return std::hash<const MeshImpl *>()(mImpl.get());
}

void DynamicMeshHandle::Set(Mesh value)
{
	mImpl->Set(move(value));
}
