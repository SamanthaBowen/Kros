#include "Listener.hpp"

#include <atomic>
#include <thread>
#include <boost/signals2/signal.hpp>

#include <Kros/Core/Runtimes/Native/detail/Channels.hpp>
#include <Kros/Core/Symbolic/detail/Serializers/Reflection.hpp>

#include "Channel.hpp"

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
	thread Thread;
	atomic_bool Continue = true;

	void HandleThread()
	{
		Channel = Channel::GetCurrent();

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
				default:
					throw logic_error("Internal Kros Error: Invalid System Event Type");
			}
		}
	}
};

Listener& Listener::GetInstance()
{
	static Listener gListener;

	return gListener;
}

Listener::Listener() :
	mImpl(unique_ptr<Impl>(new Impl()))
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
