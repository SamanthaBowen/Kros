#include "Server.hpp"

#include "Client.hpp"
#include "RequestHandlers/DispatchingRequestHandler.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;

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
