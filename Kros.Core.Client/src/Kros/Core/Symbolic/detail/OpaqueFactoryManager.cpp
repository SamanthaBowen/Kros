#include "OpaqueFactoryManager.hpp"

#include <Kros/Utils/registry_map.hpp>

#include "Kros/Core/detail/Channel.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	registry_map<OpaqueClass, unique_ptr<OpaqueFactory>>& GetFactories()
	{
		static registry_map<OpaqueClass, unique_ptr<OpaqueFactory>> gFactories;

		return gFactories;
	}

	OpaqueFactory* GetFactory(const OpaqueClass& class_)
	{
		auto& factories = GetFactories();

		auto iter = factories.find(class_);
		if (iter != factories.end())
			return iter->second.get();
		else
			return nullptr;
	}
}

registration<OpaqueClass> OpaqueFactoryManager::RegisterFactory(OpaqueClass class_, unique_ptr<OpaqueFactory> factory)
{
	// This functions should only be called from a single thread.

	return GetFactories().emplace(move(class_), move(factory));
}

shared_ptr<Opaque> OpaqueFactoryManager::Use(OpaqueAccess access)
{
	const auto& class_ = access.GetStub().GetClass();

	if (const auto factory = GetFactory(class_))
		return factory->Use(move(access));
	else
	{
		cerr << "Derived! Probably missing Factory for " << ((Object)(class_)).to_literal_string() << endl;
		// TODO: Find base factory.
		return shared_ptr<Derived<Opaque>>(new Derived<Opaque>(move(access)));
	}
}
