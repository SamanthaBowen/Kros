#include "OpaqueStub.hpp"

#include <utility>

#include "Kros/Core/detail/Channel.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueStub::OpaqueStub(OpaqueStub&& other) :
	mId(exchange(other.mId, 0)),
	mClass(move(other.mClass))
{
}

OpaqueStub::OpaqueStub(OpaqueId id) :
	mId(id),
	mClass(Channel::GetCurrent()->GetOpaqueClass(id))
{
}

OpaqueStub::OpaqueStub(OpaqueId id, uninitialized_class_t class_) :
	mId(id),
	mClass((shared_ptr<OpaqueClassImpl>)nullptr)
{
}

OpaqueStub::~OpaqueStub()
{
	if (mId)
		OpaqueManager::Release(mId);
}

OpaqueId OpaqueStub::GetId() const
{
	return mId;
}

const OpaqueClass& OpaqueStub::GetClass() const
{
	return mClass;
}
