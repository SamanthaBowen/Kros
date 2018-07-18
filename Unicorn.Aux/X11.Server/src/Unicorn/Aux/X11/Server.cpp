#include "Server.hpp"

#include "Client.hpp"
#include "LowProtocol/RawRequest.hpp"
#include "Protocol/Requests/UnknownRequest.hpp"
#include "Protocol/RequestHandlers/DispatchingRequestHandler.hpp"
#include "Protocol/UnknownReply.hpp"
#include "Protocol/Errors/UnknownError.hpp"
#include "Protocol/Events/UnknownEvent.hpp"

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

unique_ptr<Reply> Server::Deserialize(const Client &client, const RawReply &reply)
{
	return make_unique<UnknownReply>(client, reply);
}

unique_ptr<Error> Server::Deserialize(const Client &client, const RawError &error)
{
	return make_unique<UnknownError>(client, error);
}

unique_ptr<Event> Server::Deserialize(const Client &client, const RawEvent &event)
{
	return make_unique<UnknownEvent>(client, event);
}
