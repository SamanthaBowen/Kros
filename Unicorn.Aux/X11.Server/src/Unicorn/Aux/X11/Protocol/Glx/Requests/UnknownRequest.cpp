#include "UnknownRequest.hpp"

#include "Unicorn/Aux/X11/Client.hpp"
#include "Unicorn/Aux/X11/Server.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Unicorn/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;
using namespace Unicorn::Aux::X11::Protocol::Glx;

Glx::UnknownRequest::UnknownRequest(const Client &client, const RawRequest &request) :
	Glx::Request(client, request)
{
	mData1 = request.Data1;
}

Blob<ArbitrarySize> Glx::UnknownRequest::SerializeGlx(const Client &client) const
{
	return mData1;
}
