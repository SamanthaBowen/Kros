#include "GeRequestHandler.hpp"

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

void GeRequestHandler::Handle(Client &client, const Request &request)
{
	Extension *genericEvents = client.GetServer().GetExtensionManager().GenericEvents;

	if (genericEvents->GetOwns(request.GetMajorOpcode()))
		HandleGeQueryVersion(client, static_cast<const GeQueryVersion&>(request));
	else
		throw logic_error("Internal Unicorn Error: Handler screwed up.");
}

void GeRequestHandler::HandleGeQueryVersion(Client &client, const GeQueryVersion &request)
{
	//cout << "GEQueryVersion()" << endl;

	// TODO: Handle, don't forward.
	client.SendResponse(*(client.GetTrueServer().SendExpectingReply(request).get()));
}
