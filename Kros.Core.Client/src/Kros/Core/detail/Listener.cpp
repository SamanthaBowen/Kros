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

#include "Listener.hpp"

#include <atomic>
#include <thread>
#include <boost/signals2/signal.hpp>

#include <Kros/Core/Contexts/DelegatedEvaluation.hpp>
#include <Kros/Core/Runtimes/Native/detail/Channels.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Integers.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Opaques.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Reflection.hpp>

#include "Channel.hpp"
#include "ThisRuntime.hpp"

using namespace std;
using namespace boost::signals2;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native::detail;

struct Listener::Impl
{
	std::shared_ptr<Channel> Channel;
	signal<void(std::unique_ptr<const InterfaceDefinition>&)> InterfaceDefined;
	signal<void(std::shared_ptr<DelegatedEvaluation>&)> DelegatedEvaluation;
	signal<void(OpaqueId)> RuntimeProvidedOpaqueReleased;
	thread Thread;
	atomic_bool Continue = true;

	Impl()
	{
	}

	void HandleThread()
	{
		Channel = ThisRuntime::detail::GetCurrentChannel();

		while (Continue)
		{
			const auto event = Channel->ReadEvent();

			switch (event.Type)
			{
				case EventType::None:
					break;
				case EventType::InterfaceDefined:
				{
					auto dataView = array_view<uint8_t>(event.Data.data(), event.Data.size());
					auto interfaceDefinition = make_unique<const InterfaceDefinition>(Serializer<InterfaceDefinition>::Read(dataView, nullptr));
					InterfaceDefined(interfaceDefinition);
				}
					break;
				case EventType::DelegatedEvaluation:
				{
					auto dataView = array_view<uint8_t>(event.Data.data(), event.Data.size());
					auto delegatedEvaluation = Serializer<shared_ptr<Core::DelegatedEvaluation>>::Read(dataView, nullptr);
					DelegatedEvaluation(delegatedEvaluation);
				}
					break;
				case EventType::RuntimeProvidedOpaqueReleased:
				{
					auto dataView = array_view<uint8_t>(event.Data.data(), event.Data.size());
					auto opaqueId = Serializer<OpaqueId>::Read(dataView, nullptr);
					RuntimeProvidedOpaqueReleased(opaqueId);
				}
					break;
				default:
					throw logic_error("Internal Kros Error: Invalid System Event Type");
			}
		}
	}
};

Listener::Listener() :
	mImpl(make_unique<Impl>())
{
}

Listener::~Listener()
{
	mImpl->Continue = false;
	mImpl->Channel->CancelReadEvent();
}

scoped_connection Listener::SubscribeInterfaceDefined(function<void(unique_ptr<const InterfaceDefinition>&&)> handler)
{
	return
		mImpl->InterfaceDefined.connect
		(
			[handler { move(handler) }](auto& def)
			{
				handler(move(def));
			}
		);
}

scoped_connection Listener::SubscribeDelegatedEvaluation(function<void(shared_ptr<DelegatedEvaluation>&&)> handler)
{
	return
		mImpl->DelegatedEvaluation.connect
		(
			[handler { move(handler) }](auto& delegatedEvaluation)
			{
				handler(move(delegatedEvaluation));
			}
		);
}

scoped_connection Listener::SubscribeRuntimeProvidedOpaqueReleased(function<void(OpaqueId)> handler)
{
	return
		mImpl->RuntimeProvidedOpaqueReleased.connect(handler);
}
