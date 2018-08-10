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
	{
		const Xkb::Request &requestXkb = static_cast<const Xkb::Request &>(request);

		switch (requestXkb.GetMinorOpcode())
		{
			case Xkb::MinorOpcode::UseExtension:
				HandleXkbUseExtension(client, static_cast<const Xkb::UseExtension&>(requestXkb));
				break;
			default:
				HandleXkbUnknownRequest(client, requestXkb);
				break;
		}
	}
	else
		throw logic_error("Internal Unicorn Error: Handler screwed up.");
}

void KeyboardRequestHandler::HandleXkbUseExtension(Client &client, const Xkb::UseExtension &request)
{
	//cout << "XkbUseExtension()" << endl;

	// TODO: Handle, don't forward.
	auto response = client.GetTrueServer().SendExpectingReply(request).get();

	client.SendResponse(*response);
}

void KeyboardRequestHandler::HandleXkbUnknownRequest(Client &client, const Xkb::Request &request)
{
	cout << "Unsupported Xkb Minor Opcode: " << to_string(request.GetMinorOpcode()) << endl;

	// TODO: Handle, don't forward.
	client.GetTrueServer().SendWithoutExpectingReply(request);
}
