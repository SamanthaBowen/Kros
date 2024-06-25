#include "OpaqueStubImpl.hpp"

#include <utility>

#include "Kros/Core/detail/ThisRuntime.hpp"
#include "Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueStubImpl::OpaqueStubImpl(OpaqueStubImpl&& other) :
	mId(exchange(other.mId, 0)),
	mClass(move(other.mClass))
{
}

OpaqueStubImpl::OpaqueStubImpl(OpaqueId id) :
	mId(id),
	mClass(ThisRuntime::detail::GetOpaqueClass(id))
{
}

OpaqueStubImpl::OpaqueStubImpl(OpaqueId id, uninitialized_class_t class_) :
	mId(id),
	mClass(nullptr)
{
}

OpaqueStubImpl::~OpaqueStubImpl()
{
	if (mId)
		OpaqueManager::ReleaseStub(mId);
}

OpaqueId OpaqueStubImpl::GetId() const
{
	return mId;
}

const OpaqueClass& OpaqueStubImpl::GetClass() const
{
	return mClass;
}
