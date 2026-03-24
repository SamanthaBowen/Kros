/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "OpaqueClassImpl.hpp"

#include <Kros/Core/Symbolic/Opaques/detail/OpaqueManager.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueStubImpl.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueAccessImpl.hpp>
#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include "Kros/Core/detail/ThisRuntime.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClass.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Expressions;

namespace
{
	// HACK: Added to EarliestOpaqueClassRegistrations.
	//auto gOpaqueClassRegistration = OpaqueClassManager::RegisterOpaqueClass<OpaqueClassImpl>();
}

OpaqueClass OpaqueClassImpl::symbolic_type()
{
	return OpaqueClass::symbolic_type();
}

shared_ptr<OpaqueClassImpl> OpaqueClassImpl::GenerateOpaqueClassOpaqueClassImpl()
{
	const auto id = ThisRuntime::detail::GetOpaqueClassOpaqueId();
	auto stub = shared_ptr<OpaqueStubImpl>(new OpaqueStubImpl(id, OpaqueStubImpl::uninitialized_class));
	auto access = shared_ptr<OpaqueAccessImpl>(new OpaqueAccessImpl(stub));
	auto impl = shared_ptr<OpaqueClassImpl>(new OpaqueClassImpl(move(access)));

	stub->mClass = impl;
	return impl;
}

OpaqueClassImpl::OpaqueClassImpl(OpaqueAccess access) :
	Opaque(move(access))
{
}

const OpaqueClassInfo& OpaqueClassImpl::GetInfo() const
{
	// TODO: Thread-safety
	if (!mInfoCached)
	{
		mInfoCached =
			object_cast<OpaqueClassInfo>
			(
				ThisContext::Evaluate(Access { (Expression)Literal { (Object)(const_cast<OpaqueClassImpl*>(this)) }, Standard::OpaqueClass::Info::symbol() })
			);
	}

	return *mInfoCached;
}

const set<const OpaqueClassImpl*>& OpaqueClassImpl::GetIndirectOpaqueBases() const
{
	// TODO: Thread-safety
	if (!mIndirectOpaqueBasesCached)
	{
		set<const OpaqueClassImpl*> indirectOpaqueBases;

		const auto& info = GetInfo();

		for (const auto& directOpaqueBase : info.DirectOpaqueBases)
		{
			indirectOpaqueBases.insert(directOpaqueBase.mImpl.get());
			const auto& directOpaqueBaseIndirectBases = directOpaqueBase.mImpl->GetIndirectOpaqueBases();
			indirectOpaqueBases.insert(directOpaqueBaseIndirectBases.begin(), directOpaqueBaseIndirectBases.end());
		}

		mIndirectOpaqueBasesCached = indirectOpaqueBases;
	}

	return *mIndirectOpaqueBasesCached;
}

bool OpaqueClassImpl::SubtypeOf(const ConceptClass& type) const
{
	const auto& info = GetInfo();

	for (const auto& directConceptBase : info.DirectConceptBases)
	{
		if (directConceptBase.SubtypeOf(type))
			return true;
	}

	for (const auto& directOpaqueBase : info.DirectOpaqueBases)
	{
		if (directOpaqueBase.mImpl->SubtypeOf(type))
			return true;
	}

	return false;
}

bool OpaqueClassImpl::SubtypeOf(const OpaqueClassImpl* type) const
{
	if (this == type)
		return true;
	else
		return GetIndirectOpaqueBases().count(type);
}
