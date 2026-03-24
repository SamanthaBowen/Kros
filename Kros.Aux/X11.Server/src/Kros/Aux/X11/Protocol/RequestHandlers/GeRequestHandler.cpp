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
