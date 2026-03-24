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

#include "Opaque.hpp"

#include <map>
#include <unordered_map>

#include <Kros/Core/Symbolic/Opaques/OpaqueConcreteConstructor.hpp>
#include <Kros/Core/Symbolic/Opaques/detail/OpaqueStubImpl.hpp>

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	unordered_map<OpaqueId, Opaque*> gOpaques;
}

Opaque* Opaque::Get(OpaqueId id)
{
	return gOpaques.at(id);
}

Opaque::Opaque(OpaqueClass class_) :
	mStub(shared_ptr<OpaqueStubImpl>(new OpaqueStubImpl(move(class_))))
{
	gOpaques.emplace(GetId(), this);
	// Since we're locally creating this, we're going to mark as initialized.
	mStub.mImpl->Initialize(nullptr);
}

Opaque::Opaque(OpaqueClass class_, DeferredOpaqueInitialization_t) :
	mStub(shared_ptr<OpaqueStubImpl>(new OpaqueStubImpl(move(class_))))
{
	gOpaques.emplace(GetId(), this);
	// We're explicitly deferring initialization.
}

Opaque::Opaque(OpaqueConcreteConstructor constructor) :
	mStub(shared_ptr<OpaqueStubImpl>(new OpaqueStubImpl(constructor.GetConstructedClass())))
{
	mStub.mImpl->Construct(move(constructor));
	gOpaques.emplace(GetId(), this);
	// Since we're going through the proper creation process, we're leaving initialization to the outside.
}

Opaque::Opaque(uninitialized_class_t class_) :
	mStub(shared_ptr<OpaqueStubImpl>(new OpaqueStubImpl(move(class_))))
{
	gOpaques.emplace(GetId(), this);
}

Opaque::Opaque(OpaqueStub stub) :
	mStub(move(stub))
{
	if (mStub.mImpl->GetIsProvisionUsed())
	{
		gOpaques.emplace(GetId(), this);
	}
	else
		throw logic_error("Can only materialize an Opaque from and existing Stub if the Opaque has a Used Provision.");
}

Opaque::~Opaque()
{
	gOpaques.erase(GetId());
	mStub.mImpl->ReleaseOpaque();
}

void Opaque::Initialize()
{
	mStub.mImpl->Initialize(shared_from_this());
}

OpaqueId Opaque::GetId() const
{
	return mStub.GetId();
}

const OpaqueClass& Opaque::GetClass() const
{
	return mStub.GetClass();
}
