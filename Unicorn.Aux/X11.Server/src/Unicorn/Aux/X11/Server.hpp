#ifndef Unicorn_Aux_X11_Server_hpp
#define Unicorn_Aux_X11_Server_hpp

#include <memory>
#include <unordered_set>

#include "SetupHandler.hpp"
#include "Protocol/RequestHandler.hpp"
#include "Protocol/Request.hpp"
#include "Protocol/Reply.hpp"
#include "Protocol/Error.hpp"
#include "Protocol/Event.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Client;
	class TrueServer;

	class Server
	{
		friend X11::Client;
		friend X11::TrueServer;

		public:
			Server();
			~Server();

			Client *AddClient(int fd);
		private:
			std::unordered_set<Client*> mClients;

			SetupHandler mSetupHandler;
			std::unique_ptr<Protocol::RequestHandler> mRequestHandler;

			std::unique_ptr<Protocol::Request> Deserialize(const Client &client, const LowProtocol::RawRequest &request);
			std::unique_ptr<Protocol::Reply> Deserialize(const Client &client, const LowProtocol::RawReply &reply);
			std::unique_ptr<Protocol::Error> Deserialize(const Client &client, const LowProtocol::RawError &error);
			std::unique_ptr<Protocol::Event> Deserialize(const Client &client, const LowProtocol::RawEvent &event);
	};
}
}
}

#endif
