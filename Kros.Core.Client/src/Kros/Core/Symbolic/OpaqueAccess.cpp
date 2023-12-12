#include "Kros/Core/Symbolic/OpaqueAccess.hpp"

#include <Kros/Core/Symbolic/detail/OpaqueAccessImpl.hpp>
#include <Kros/Core/Symbolic/detail/OpaqueManager.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueAccess::OpaqueAccess(const shared_ptr<Opaque>& other) :
	OpaqueAccess(other.get())
{
}

OpaqueAccess::OpaqueAccess(Opaque* other) :
	OpaqueAccess(other->__Kros_Access)
{
}

OpaqueAccess::~OpaqueAccess()
{
}

OpaqueStub OpaqueAccess::GetStub() const
{
	return mImpl->GetStub();
}

OpaqueId OpaqueAccess::GetId() const
{
	return mImpl->GetId();
}

const OpaqueClass& OpaqueAccess::GetClass() const
{
	return mImpl->GetClass();
}
