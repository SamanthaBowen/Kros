#include "OpaqueClassManager.hpp"

#include <Kros/Utils/registry_map.hpp>

#include <Kros/Core/Symbolic/Opaques/OpaqueClassInfo.hpp>

#include "Derived.hpp"

using namespace std;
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

	OpaqueClassAdaptor* GetAdaptor(const OpaqueClass& class_)
	{
		auto& adaptors = GetAdaptors();

		auto iter = adaptors.find(class_);
		if (iter != adaptors.end())
			return iter->second.get();
		else
			return nullptr;
	}

	OpaqueClassAdaptor* GetNearestAdaptor(const OpaqueClass& class_)
	{
		OpaqueClassAdaptor* candidate = nullptr;

		for (const auto& directOpaqueBase : class_.GetInfo().DirectOpaqueBases)
		{
			OpaqueClassAdaptor* adaptor = GetAdaptor(directOpaqueBase);

			if (!adaptor)
				adaptor = GetNearestAdaptor(directOpaqueBase);

			if (candidate)
			{
				// TODO: A better way to handle this.
				throw logic_error("Derived of multiple base Opaque Classes not supported.");
			}
			else
				candidate = adaptor;
		}

		return candidate;
	}
}

registration<OpaqueClass> OpaqueClassManager::Register(OpaqueClass class_, unique_ptr<OpaqueClassAdaptor> adaptor)
{
	// This functions should only be called from a single thread.

	return GetAdaptors().emplace(move(class_), move(adaptor));
}

shared_ptr<Opaque> OpaqueClassManager::Construct(OpaqueConcreteConstructor constructor)
{
	const auto& class_ = constructor.GetConstructedClass();

	if (const auto adaptor = GetAdaptor(class_))
		return adaptor->Construct(move(constructor));
	else if (const auto adaptor = GetNearestAdaptor(class_))
		return adaptor->ConstructDerived(move(constructor));
	else
		return shared_ptr<Derived<Opaque>>(new Derived<Opaque>(move(constructor)));
}
