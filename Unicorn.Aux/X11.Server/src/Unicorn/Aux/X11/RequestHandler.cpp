#include "RequestHandler.hpp"

#include "Client.hpp"

using namespace std;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

void RequestHandler::Handle(Client &client, MajorOpcode majorOpcode, Message message)
{
	client.GetServerChannel().Send(message);
}
