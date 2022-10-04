#include <mutex>
#include <shared_mutex>

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Runtimes/Runtime.hpp"

#include "Channel.hpp"
#include "Listener.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;

namespace
{
	unordered_map<Interface, shared_ptr<const InterfaceDefinition>>& GetInterfaceDefinitions()
	{
		static unordered_map<Interface, shared_ptr<const InterfaceDefinition>> gInterfaceDefinitions;
		return gInterfaceDefinitions;
	}

	shared_mutex& GetInterfaceDefinitionsMutex()
	{
		static shared_mutex gInterfaceDefinitionsMutex;
		return gInterfaceDefinitionsMutex;
	}

	void SetInterfaceDefinition(unique_ptr<const InterfaceDefinition>&& interfaceDefinition)
	{
		auto& interfaceDefinitions = GetInterfaceDefinitions();
		auto key = interfaceDefinition->GetInterface();

		if (interfaceDefinitions.count(key))
			interfaceDefinitions.at(move(key)) = move(interfaceDefinition);
		else
			interfaceDefinitions.emplace(move(key), move(interfaceDefinition));
	}

	Listener& InitListener()
	{
		auto& listener = Listener::GetInstance();

		listener.SubscribeInterfaceDefined(&SetInterfaceDefinition);

		return listener;
	}

	void ListenInterface(const Interface& interface)
	{
		static Channel gChannel;

		auto definition = gChannel.TryGetInterfaceDefinition(interface);

		if (definition)
			SetInterfaceDefinition(move(definition));
	}
}

namespace Kros::Core::ThisDomain
{
	shared_ptr<const InterfaceDefinition> TryGetInterfaceDefinition(const Interface& interface)
	{
		auto& interfaceDefinitions = GetInterfaceDefinitions();
		shared_ptr<const InterfaceDefinition> result = nullptr;

		ListenInterface(interface);

		{
			shared_lock lk { GetInterfaceDefinitionsMutex() };

			auto iter = interfaceDefinitions.find(interface);
			if (iter != interfaceDefinitions.end())
				result = iter->second;
		}

		return result;
	}
}
