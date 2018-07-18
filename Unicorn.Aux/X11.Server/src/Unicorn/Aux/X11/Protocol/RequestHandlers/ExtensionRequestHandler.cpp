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
			HandleQueryExtension(client, request);
			break;
		default:
			// TODO: Error.
			break;
	}
}

void ExtensionRequestHandler::HandleQueryExtension(Client &client, const Request &request)
{
	throw logic_error("Not Implemented");

	/*
	latin1 name;

	LowProtocol::BlobReader reader(request.GetData1(), client.GetEndian());
	uint16_t nameSize;
	reader.Read(nameSize);
	name.resize(nameSize);
	reader.ReadPad<2>();
	reader.Read(name.data(), name.size());

	cout <<
		"QueryExtension" <<
		"[" << (request.GetSequenceNumber() ? int(uint16_t(*request.GetSequenceNumber())) : int(-1)) << "]" <<
		"(\"" << utf8(name) << "\")" << endl;

	auto response = client.GetTrueServer().SendExpectingResponse(request).get();
	// TODO: Parse Response
	client.SendResponse(*response);
	*/
}
