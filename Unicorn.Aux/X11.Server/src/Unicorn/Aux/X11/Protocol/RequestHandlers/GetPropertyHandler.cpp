#include "GetPropertyHandler.hpp"

#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Aux/X11/latin1.hpp"
#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

void GetPropertyHandler::Handle(Client &client, const Request &request)
{
	throw logic_error("Not Implemented");

	/*
	const auto endian = client.GetEndian();

	bool delete_;
	uint32_t window;
	uint32_t propertyAtom;
	uint32_t typeAtom;
	uint32_t offsetInWords;
	uint32_t lengthInWords;

	LowProtocol::BlobReader reader0(request.GetData0(), endian);
	reader0.Read(delete_);

	LowProtocol::BlobReader reader1(request.GetData1(), client.GetEndian());
	reader1.Read(window);
	reader1.Read(propertyAtom);
	reader1.Read(typeAtom);
	reader1.Read(offsetInWords);
	reader1.Read(lengthInWords);

	cout <<
		"GetProperty(" <<
		window << ", " <<
		propertyAtom << ", " <<
		typeAtom << ", " <<
		offsetInWords << ", " <<
		lengthInWords << ", " <<
		delete_ <<
		")" << endl;

	auto responseF = client.GetTrueServer().SendExpectingResponse(request);
	client.SendResponse(*(responseF.get()));
	*/
}
