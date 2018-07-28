#include "ExtensionRequestHandler.hpp"

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Protocol/Request.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

void ExtensionRequestHandler::Handle(Client &client, const Request &request)
{
	switch (request.GetMajorOpcode())
	{
		case MajorOpcode::QueryExtension:
			HandleQueryExtension(client, static_cast<const QueryExtension&>(request));
			break;
		default:
			// TODO: Error.
			break;
	}
}

void ExtensionRequestHandler::HandleQueryExtension(Client &client, const QueryExtension &request)
{
	cout <<
		"QueryExtension" <<
		"(\"" << utf8(request.GetName()) << "\")" << endl;

	// TODO: Handle, don't forward.
	client.GetTrueServer().SendWithoutExpectingResponse(request);
}
