#include "ColormapRequestHandler.hpp"

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

void ColormapRequestHandler::Handle(Client &client, const Request &request)
{
	switch (request.GetMajorOpcode())
	{
		case MajorOpcode::CreateColormap:
			HandleCreateColormap(client, static_cast<const CreateColormap&>(request));
			break;
		default:
			throw logic_error("Internal Unicorn Error: Handler screwed up.");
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
