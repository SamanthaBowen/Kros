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

#include "AtomRequestHandler.hpp"

#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Aux/X11/latin1.hpp"
#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::Protocol;

void AtomRequestHandler::Handle(Client &client, const Request &request)
{
	switch (request.GetMajorOpcode())
	{
		case MajorOpcode::InternAtom:
			HandleInternAtom(client, static_cast<const InternAtom&>(request));
			break;
		case MajorOpcode::GetAtomName:
			HandleGetAtomName(client, request);
			break;
		default:
			throw logic_error("Internal Kros Error: Handler screwed up.");
			break;
	}
}

void AtomRequestHandler::HandleInternAtom(Client &client, const InternAtom &request)
{
	//cout << "InternAtom(\"" << utf8(request.GetName()) << "\", " << request.GetOnlyIfExists() << ") -> ";

	// TODO: Handle, don't forward.
	auto responseF = client.GetTrueServer().SendExpectingReply(request);
	unique_ptr<Response> response;

	Atom *atom = nullptr;

	if (client.GetServer().TryGetAtom(request.GetName(), atom))
	{
		//cout << "atom\"" << utf8(atom->GetName()) << "\"";

		response = responseF.get();
	}
	else
	{
		response = responseF.get();

		if (const InternAtom::Reply *reply = dynamic_cast<const InternAtom::Reply *>(response.get()))
		{
			atom = client.GetServer().CreateAtom(reply->GetAtomId(), request.GetName());
			//cout << "NEW atom\"" << utf8(atom->GetName()) << "\"";
		}
		//else
			//cout << "ERROR";
	}

	cout << endl;

	client.SendResponse(*response);
}

void AtomRequestHandler::HandleGetAtomName(Client &client, const Request &request)
{
	// TODO: Intercept

	client.GetTrueServer().SendWithoutExpectingReply(request);
}
