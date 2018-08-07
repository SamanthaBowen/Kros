#include "Request.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;
using namespace Unicorn::Aux::X11::Protocol::Glx;

Glx::Request::Request(const Client &client, const RawRequest &request) :
	Protocol::Request(client, request)
{
	const auto endian = client.GetEndian();

	BlobReader reader0(request.Data0, endian);
	reader0.Read(mMinorOpcode);

	mData1 = request.Data1;
}

unique_ptr<RawRequest> Glx::Request::Serialize(const Client &client) const
{
	auto rawRequest = Protocol::Request::Serialize(client);
	const auto endian = client.GetEndian();

	BlobWriter writer0(endian);
	writer0.Write(mMinorOpcode);

	rawRequest->Data0 = writer0.Build();
	rawRequest->Data1 = mData1;

	return rawRequest;
}
