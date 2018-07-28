#include "AtomRequestHandler.hpp"

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "../../latin1.hpp"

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
			// TODO: Error.
			break;
	}
}

void AtomRequestHandler::HandleInternAtom(Client &client, const InternAtom &request)
{
	cout << "InternAtom(\"" << utf8(request.GetName()) << "\", " << request.GetOnlyIfExists() << ")" << endl;

	// TODO: Handle, don't forward.
	auto responseF = client.GetTrueServer().SendExpectingResponse(request);
	client.SendResponse(*(responseF.get()));
}

void AtomRequestHandler::HandleGetAtomName(Client &client, const Request &request)
{
	// TODO: Intercept

	client.GetTrueServer().SendWithoutExpectingResponse(request);
}
