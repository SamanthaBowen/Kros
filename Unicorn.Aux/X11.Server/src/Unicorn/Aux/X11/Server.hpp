#ifndef Unicorn_Aux_X11_Server_hpp
#define Unicorn_Aux_X11_Server_hpp

#include <memory>
#include <unordered_set>

#include "SetupHandler.hpp"
#include "RequestHandler.hpp"
#include "Protocol/Request.hpp"

namespace Unicorn
{
namespace Aux
{
namespace X11
{
	class Client;

	class Server
	{
		friend X11::Client;

		public:
			Server();
			~Server();

			Client *AddClient(int fd);
		private:
			std::unordered_set<Client*> mClients;

			SetupHandler mSetupHandler;
			std::unique_ptr<RequestHandler> mRequestHandler;

			std::unique_ptr<Protocol::Request> Deserialize(const Client &client, const LowProtocol::RawRequest &request);
	};
}
}
}

#endif
