#include "ColormapRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

void ColormapRequestHandler::Handle(Client &client, const Request &request)
{
	switch (request.GetMajorOpcode())
	{
		case MajorOpcode::CreateColormap:
			HandleCreateColormap(client, static_cast<const CreateColormap&>(request));
			break;
		default:
			throw logic_error("Internal Kros Error: Handler screwed up.");
			break;
	}
}

void ColormapRequestHandler::HandleCreateColormap(Client &client, const CreateColormap &request)
{
	cout << "CreateColormap(" << request.GetId() << ", ...)" << endl;

	// TODO: Handle, don't forward.
	client.GetTrueServer().SendWithoutExpectingReply(request);

	client.GetServer().CreateColormap(request.GetId(), request.GetWindow()->GetScreen(), request.GetVisual());
}
