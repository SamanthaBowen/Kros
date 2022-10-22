#include "OpaqueClassImpl.hpp"

#include <Kros/Core/Symbolic/detail/OpaqueManager.hpp>
#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include "Kros/Core/detail/Channel.hpp"
#include "Kros/Core/Symbolic/OpaqueClass.hpp"
#include "Kros/Core/Symbolic/detail/OpaqueFactoryManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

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

const OpaqueClassInfo& OpaqueClassImpl::GetInfo() const
{
	// TODO: Thread-safety
	if (!mInfoCached)
	{
		mInfoCached = (OpaqueClassInfo)ThisContext::Evaluate(Access { (Expression)Literal { (Object)(const_cast<OpaqueClassImpl*>(this)) }, Standard::OpaqueClass::Info::symbol() });
	}

	return *mInfoCached;
}

const set<const OpaqueClassImpl*>& OpaqueClassImpl::GetIndirectBases() const
{
	// TODO: Thread-safety
	if (!mIndirectBasesCached)
	{
		set<const OpaqueClassImpl*> indirectBases;

		const auto& info = GetInfo();

		for (const auto& directBase : info.DirectBases)
		{
			indirectBases.insert(directBase.mImpl.get());
			const auto& directBaseIndirectBases = directBase.mImpl->GetIndirectBases();
			indirectBases.insert(directBaseIndirectBases.begin(), directBaseIndirectBases.end());
		}

		mIndirectBasesCached = indirectBases;
	}

	return *mIndirectBasesCached;
}

bool OpaqueClassImpl::SubtypeOf(const OpaqueClassImpl* type) const
{
	if (this == type)
		return true;
	else
		return GetIndirectBases().count(type);
}
