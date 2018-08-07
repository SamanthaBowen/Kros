#include "KeyboardRequestHandler.hpp"

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

void KeyboardRequestHandler::Handle(Client &client, const Request &request)
{
	Extension *keyboard = client.GetServer().GetExtensionManager().Keyboard;

	if (keyboard->GetOwns(request.GetMajorOpcode()))
		HandleXkbRequest(client, static_cast<const Xkb::Request&>(request));
	else
		throw logic_error("Internal Unicorn Error: Handler screwed up.");
}

void KeyboardRequestHandler::HandleXkbRequest(Client &client, const Xkb::Request &request)
{
	cout << "Unsupported Xkb Minor Opcode: " << to_string(request.GetMinorOpcode()) << endl;

	// TODO: Handle, don't forward.
	client.GetTrueServer().SendWithoutExpectingReply(request);
}
