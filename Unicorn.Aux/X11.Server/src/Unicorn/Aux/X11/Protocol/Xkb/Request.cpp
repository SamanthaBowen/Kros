#include "Request.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace boost::endian;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;
using namespace Unicorn::Aux::X11::Protocol::Xkb;

MinorOpcode Xkb::Request::GetMinorOpcode(const RawRequest &request)
{
	MinorOpcode minorOpcode;

	// We can use any endian since its just one byte.
	BlobReader reader0(request.Data0, order::native);
	reader0.Read(minorOpcode);
	return minorOpcode;
}

Xkb::Request::Request(const Client &client, const RawRequest &request) :
	Protocol::Request(client, request)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(request.Data0, endian);
	reader0.Read(mMinorOpcode);
}

unique_ptr<RawRequest> Xkb::Request::Serialize(const Client &client) const
{
	auto rawRequest = Protocol::Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mMinorOpcode);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = SerializeXkb(client);

	return rawRequest;
}

uint8_t Xkb::Request::GetMinorOpcodeByte() const
{
	return uint8_t(GetMinorOpcode());
}
