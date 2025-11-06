#include "OpaqueAccess.hpp"

#include <Kros/Core/Symbolic/Opaques/Opaque.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueAccessImpl.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp>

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

string OpaqueAccess::to_string() const
{
	// TODO: Use hex.
	return "opaque(" + std::to_string(GetId()) + ")";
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

shared_ptr<Opaque> OpaqueAccess::GetOpaqueImpl() const
{
	return OpaqueManager::GetOpaque(*this);
}
