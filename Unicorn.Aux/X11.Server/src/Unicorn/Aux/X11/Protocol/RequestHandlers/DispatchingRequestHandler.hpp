#ifndef Unicorn_Aux_X11_Protocol_RequestHandlers_DispatchingRequestHandler_hpp
#define Unicorn_Aux_X11_Protocol_RequestHandlers_DispatchingRequestHandler_hpp

#include <list>
#include <memory>
#include <unordered_map>
#include "../RequestHandler.hpp"

namespace Unicorn::Aux::X11
{
	class Extension;
	class Server;

	namespace Protocol
	{
		class DispatchingRequestHandler :
			public RequestHandler
		{
			public:
				DispatchingRequestHandler(Server &server);

				virtual void Handle(Client &client, const Protocol::Request &request) override;
				void AddHandler(MajorOpcode majorOpcode, std::shared_ptr<RequestHandler> subhandler);
				void AddHandler(Extension *extension, std::shared_ptr<RequestHandler> subhandler);
			private:
				std::unordered_map<MajorOpcode, std::shared_ptr<RequestHandler>> mSubhandlers;
				std::list<std::pair<Extension*, std::shared_ptr<RequestHandler>>> mUnregisteredExtensionSubhandlers;

				void UpdateUnregisteredExtensions();
		};
	}
}

#endif
