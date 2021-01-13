#include "GeRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

void GeRequestHandler::Handle(Client &client, const Request &request)
{
	Extension *genericEvents = client.GetServer().GetExtensionManager().GenericEvents;

	if (genericEvents->GetOwns(request.GetMajorOpcode()))
		HandleGeQueryVersion(client, static_cast<const GeQueryVersion&>(request));
	else
		throw logic_error("Internal Kros Error: Handler screwed up.");
}

void GeRequestHandler::HandleGeQueryVersion(Client &client, const GeQueryVersion &request)
{
	//cout << "GEQueryVersion()" << endl;

	// TODO: Handle, don't forward.
	client.SendResponse(*(client.GetTrueServer().SendExpectingReply(request).get()));
}
