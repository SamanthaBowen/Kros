#include "OpaqueClassImpl.hpp"

#include <Kros/Core/Symbolic/detail/OpaqueManager.hpp>

#include "Kros/Core/detail/Channel.hpp"
#include "Kros/Core/Symbolic/OpaqueClass.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueFactoryManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	// HACK: Added to EarliestOpaqueClassRegistrations.
	//auto gOpaqueClassRegistration = OpaqueFactoryManager::RegisterOpaqueClass<OpaqueClassImpl>();
}

OpaqueClass OpaqueClassImpl::symbolic_type()
{
	return OpaqueClass::symbolic_type();
}

shared_ptr<OpaqueClassImpl> OpaqueClassImpl::GenerateOpaqueClassOpaqueClassImpl()
{
	const auto id = Channel::GetCurrent()->GetOpaqueClassOpaqueId();
	auto stub = shared_ptr<detail::OpaqueStub>(new detail::OpaqueStub(id, OpaqueStub::uninitialized_class));
	auto impl = shared_ptr<OpaqueClassImpl>(new OpaqueClassImpl(move(stub)));

	impl->__Kros_Stub->mClass = impl;
	return impl;
}

OpaqueClassImpl::OpaqueClassImpl(shared_ptr<detail::OpaqueStub> stub) :
	Opaque(move(stub))
{
}

bool OpaqueClassImpl::SubtypeOf(const OpaqueClassImpl* type) const
{
	// TODO: Use OpaqueClassInfo
	return this == type;
}
