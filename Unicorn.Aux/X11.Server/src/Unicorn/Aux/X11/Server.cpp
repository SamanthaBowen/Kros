#include "Server.hpp"

#include "Client.hpp"
#include "RequestHandlers/DispatchingRequestHandler.hpp"
#include "LowProtocol/RawRequest.hpp"
#include "Protocol/Requests/UnknownRequest.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;
using namespace Unicorn::Aux::X11::LowProtocol;

Server::Server()
{
	mRequestHandler = make_unique<DispatchingRequestHandler>();
}

Server::~Server()
{
	unordered_set<Client*> clients = mClients;

	for (auto &&client : clients)
		delete client;
}

Client *Server::AddClient(int fd)
{
	Client *client = new Client(this, fd);

	mClients.emplace(client);
	return client;
}

unique_ptr<Request> Server::Deserialize(const Client &client, const RawRequest &request)
{
	return make_unique<UnknownRequest>(client, request);
}
