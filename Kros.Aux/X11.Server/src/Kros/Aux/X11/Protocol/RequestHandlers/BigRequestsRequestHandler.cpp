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

#include "BigRequestsRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

void BigRequestsRequestHandler::Handle(Client &client, const Request &request)
{
	Extension *bigRequests = client.GetServer().GetExtensionManager().BigRequests;

	if (bigRequests->GetOwns(request.GetMajorOpcode()))
		HandleBigReqEnable(client, static_cast<const BigReqEnable&>(request));
	else
		throw logic_error("Internal Kros Error: Handler screwed up.");
}

void BigRequestsRequestHandler::HandleBigReqEnable(Client &client, const BigReqEnable &request)
{
	//cout << "BigReqEnable()" << endl;

	// TODO: Handle, don't forward.
	auto responseF = client.GetTrueServer().SendExpectingReply(request);
	unique_ptr<Response> response;

	response = responseF.get();

	client.SendResponse(*response);
}
