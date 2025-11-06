#include "OpaqueAccess.hpp"

#include <Kros/Core/Symbolic/Opaques/detail/OpaqueAccessImpl.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp>

#include "Kros/Core/Symbolic/Opaques/Opaque.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

OpaqueAccess::OpaqueAccess(Opaque* other) :
	OpaqueAccess(other->GetAccess())
{
}

OpaqueAccess::~OpaqueAccess()
{
}

string OpaqueAccess::to_string() const
{
	// TODO: implement
	return "opaque {...}";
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
	return mImpl;
}
