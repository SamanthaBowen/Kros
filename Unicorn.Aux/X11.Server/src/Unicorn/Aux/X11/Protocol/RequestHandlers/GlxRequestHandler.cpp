#include "GlxRequestHandler.hpp"

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

void GlxRequestHandler::Handle(Client &client, const Request &request)
{
	Extension *glx = client.GetServer().GetExtensionManager().Glx;

	if (glx->GetOwns(request.GetMajorOpcode()))
		HandleGlxRequest(client, static_cast<const Glx::Request&>(request));
	else
		throw logic_error("Internal Unicorn Error: Handler screwed up.");
}

void GlxRequestHandler::HandleGlxRequest(Client &client, const Glx::Request &request)
{
	cout << "Unsupported Glx Minor Opcode: " << to_string(request.GetMinorOpcode()) << endl;

	// TODO: Handle, don't forward.
	client.GetTrueServer().SendWithoutExpectingReply(request);
}
