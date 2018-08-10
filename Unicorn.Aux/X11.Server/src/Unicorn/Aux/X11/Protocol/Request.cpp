#include "Request.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

Request::Request(const Client &client, const RawRequest &request) :
	mSequenceNumber(request.SequenceNumber),
	mMajorOpcode(request.MajorOpcode)
{
}

unique_ptr<RawRequest> Request::Serialize(const Client &client) const
{
	auto rawRequest = make_unique<RawRequest>();

	rawRequest->SequenceNumber = mSequenceNumber;
	rawRequest->MajorOpcode = mMajorOpcode;

	return rawRequest;
}

uint8_t Request::GetMinorOpcodeByte() const
{
	return 0;
}
