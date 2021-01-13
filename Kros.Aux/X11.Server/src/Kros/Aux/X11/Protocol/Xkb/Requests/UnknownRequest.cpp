#include "UnknownRequest.hpp"

#include "Kros/Aux/X11/Client.hpp"
#include "Kros/Aux/X11/Server.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobReader.hpp"
#include "Kros/Aux/X11/LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;
using namespace Kros::Aux::X11::Protocol::Xkb;

Xkb::UnknownRequest::UnknownRequest(const Client &client, const RawRequest &request) :
	Xkb::Request(client, request)
{
	mData1 = request.Data1;
}

Blob<ArbitrarySize> Xkb::UnknownRequest::SerializeXkb(const Client &client) const
{
	return mData1;
}
