#include "GcRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

void GcRequestHandler::Handle(Client &client, const Request &request)
{
	switch (request.GetMajorOpcode())
	{
		case MajorOpcode::CreateGC:
			HandleCreateGc(client, static_cast<const CreateGc&>(request));
			break;
		default:
			throw logic_error("Internal Kros Error: Handler screwed up.");
			break;
	}
}

void GcRequestHandler::HandleCreateGc(Client &client, const CreateGc &request)
{
	//cout << "CreateGC(...)" << endl;

	// TODO: Handle, don't forward.
	client.GetTrueServer().SendWithoutExpectingReply(request);

	client.GetServer().CreateGraphicsContext(request.GetId(), request.GetDrawable(), request.GetOptions());
}
