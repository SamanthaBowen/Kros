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
			HandleInternAtom(client, request);
			break;
		case MajorOpcode::GetAtomName:
			HandleGetAtomName(client, request);
			break;
		default:
			// TODO: Error.
			break;
	}

	auto responseF = client.GetTrueServer().SendExpectingResponse(request);
	client.SendResponse(*(responseF.get()));
}

void AtomRequestHandler::HandleInternAtom(Client &client, const Request &request)
{
	throw logic_error("Not Implemented");

	/*
	const auto endian = client.GetEndian();

	bool onlyIfExists;
	latin1 name;

	LowProtocol::BlobReader reader0(request.GetData0(), endian);
	reader0.Read(onlyIfExists);

	LowProtocol::BlobReader reader1(request.GetData1(), client.GetEndian());
	uint16_t nameSize;
	reader1.Read(nameSize);
	name.resize(nameSize);
	reader1.ReadPad<2>();
	reader1.Read(name.data(), name.size());

	cout << "InternAtom(\"" << utf8(name) << "\", " << onlyIfExists << ")" << endl;
	*/
}

void AtomRequestHandler::HandleGetAtomName(Client &client, const Request &request)
{
	throw logic_error("Not Implemented");

	/*
	const auto endian = client.GetEndian();

	uint32_t atom;

	LowProtocol::BlobReader reader(request.GetData1(), endian);
	reader.Read(atom);

	cout << "GetAtomName(" << atom << ")" << endl;
	*/
}
