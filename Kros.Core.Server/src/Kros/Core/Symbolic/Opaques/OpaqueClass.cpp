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

#include "Kros/Core/Symbolic/Opaques/OpaqueClass.hpp"

#include <mutex>
#include <shared_mutex>
#include <unordered_map>

#include <Kros/Utils/Casts.hpp>
#include <Kros/Core/Symbolic/Standard/Standard.hpp>

#include "detail/OpaqueClassImpl.hpp"

#include "Kros/Core/Symbolic/Opaques/ConcreteConstructor.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassCreation.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassInit.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueClassPrivate.hpp"
#include "Kros/Core/Symbolic/Opaques/OpaqueProcFunc.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	OpaqueClass ExportOpaqueClass(OpaqueClass class_)
	{
		OpaqueClassManager::Register<OpaqueClassImpl>(class_).detach();
		return class_;
	}
}

OpaqueClass OpaqueClass::symbolic_type()
{
	static OpaqueClass sInstance = ExportOpaqueClass(OpaqueClassImpl::GetBootstrappedClasses().OpaqueClass);

	return sInstance;
}

OpaqueClass OpaqueClass::Create(OpaqueClassCreation creation)
{
	auto obj = make_shared<OpaqueClassImpl>(move(creation), DeferredOpaqueInitialization);
	obj->Initialize();
	return obj;
}

OpaqueClass OpaqueClass::Create(OpaqueClassInfo info, std::function<OpaqueClassInit (OpaqueClassPrivate<void>)> classInitializer)
{
	return
		Create
		(
			OpaqueClassCreation
			{
				std::move(info),
				OpaqueProcFunc(std::move(classInitializer))
			}
		);
}

OpaqueClass::OpaqueClass(shared_ptr<OpaqueClassImpl> impl) :
	mImpl(move(impl))
{
}

OpaqueClass::OpaqueClass(nullptr_t impl) :
	mImpl(move(impl))
{
}

OpaqueClass::OpaqueClass(shared_ptr<Opaque> other) :
	mImpl(checked_dynamic_pointer_cast<OpaqueClassImpl>(move(other)))
{
}

OpaqueClass::~OpaqueClass()
{
}

OpaqueClass::operator shared_ptr<Opaque>() const
{
	return mImpl;
}

OpaqueClassInfo OpaqueClass::GetInfo() const
{
	return mImpl->GetInfo();
}

bool OpaqueClass::SubtypeOf(const ConceptClass& type) const
{
	return mImpl->SubtypeOf(type);
}

bool OpaqueClass::SubtypeOf(const DataClass& type) const
{
	return Standard::Opaque::value().SubtypeOf(type);
}

bool OpaqueClass::SubtypeOf(const OpaqueClass& type) const
{
	return mImpl->SubtypeOf(type.mImpl.get());
}

Nullable<Function> OpaqueClass::GetStandardConstructorFunction() const
{
	return mImpl->GetStandardConstructorFunction();
}

shared_ptr<Opaque> OpaqueClass::CreateInstance(Object argument) const
{
	return object_cast<ConcreteConstructor>(GetStandardConstructorFunction().value().Apply(move(argument))).CreateInstance();
}
