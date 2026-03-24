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

#include "OpaqueClassManager.hpp"

#include <cupl/registries/registry_map.hpp>

#include "Derived.hpp"

using namespace std;
using namespace cupl;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	registry_map<OpaqueClass, unique_ptr<OpaqueClassAdaptor>>& GetAdaptors()
	{
		static registry_map<OpaqueClass, unique_ptr<OpaqueClassAdaptor>> gAdaptors;

		return gAdaptors;
	}
}

registration<OpaqueClass> OpaqueClassManager::Register(OpaqueClass class_, unique_ptr<OpaqueClassAdaptor> adaptor)
{
	// This functions should only be called from a single thread.

	return GetAdaptors().emplace(move(class_), move(adaptor));
}

shared_ptr<Opaque> OpaqueClassManager::Use(OpaqueAccess access)
{
	const auto& class_ = access.GetStub().GetClass();

	if (const auto opaque = TryUseAdaptor(class_, access))
		return opaque;
	else if (const auto opaque = TryUseDerivedNearestAdaptor(class_, access))
		return opaque;
	else
		return shared_ptr<Derived<Opaque>>(new Derived<Opaque>(move(access)));
}

shared_ptr<Opaque> OpaqueClassManager::TryUseAdaptor(const OpaqueClass& class_, OpaqueAccess& access)
{
	shared_ptr<Opaque> opaque;

	GetAdaptors().cvisit
	(
		class_,
		[&access, &opaque](const auto& entry)
		{
			opaque = entry.second->Use(move(access));
		}
	);

	return opaque;
}

shared_ptr<Opaque> OpaqueClassManager::TryUseDerivedAdaptor(const OpaqueClass& class_, OpaqueAccess& access)
{
	shared_ptr<Opaque> opaque;

	GetAdaptors().cvisit
	(
		class_,
		[&access, &opaque](const auto& entry)
		{
			opaque = entry.second->UseDerived(move(access));
		}
	);

	return opaque;
}

shared_ptr<Opaque> OpaqueClassManager::TryUseDerivedNearestAdaptor(const OpaqueClass& class_, OpaqueAccess& access)
{
	shared_ptr<Opaque> candidate = nullptr;

	for (const auto& directOpaqueBase : class_.GetInfo().DirectOpaqueBases)
	{
		auto opaque = TryUseDerivedAdaptor(directOpaqueBase, access);

		if (!opaque)
			opaque = TryUseDerivedNearestAdaptor(directOpaqueBase, access);

		if (candidate)
		{
			// TODO: A better way to handle this.
			throw logic_error("Derived of multiple base Opaque Classes not supported.");
		}
		else
			candidate = move(opaque);
	}

	return candidate;
}
