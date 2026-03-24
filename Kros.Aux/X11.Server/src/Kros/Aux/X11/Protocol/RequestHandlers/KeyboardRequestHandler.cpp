/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "KeyboardRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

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
		throw logic_error("Internal Kros Error: Handler screwed up.");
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
