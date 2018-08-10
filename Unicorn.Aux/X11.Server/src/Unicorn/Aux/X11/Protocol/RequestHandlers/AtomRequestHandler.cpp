#include "AtomRequestHandler.hpp"

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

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
			throw logic_error("Internal Unicorn Error: Handler screwed up.");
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
