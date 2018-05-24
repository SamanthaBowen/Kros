#include "UnknownRequest.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

UnknownRequest::UnknownRequest(const Client &client, const RawRequest &request) :
	Request(client, request),
	mData0(request.Data0),
	mData1(request.Data1)
{
}

unique_ptr<RawRequest> UnknownRequest::Serialize(const Client &client) const
{
	auto rawRequest = Request::Serialize(client);

	rawRequest->Data0 = mData0;
	rawRequest->Data1 = mData1;

	return rawRequest;
}
