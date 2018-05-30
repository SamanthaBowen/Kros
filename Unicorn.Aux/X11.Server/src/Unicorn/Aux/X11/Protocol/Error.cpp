#include "Error.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

Error::Error(const Client &client, const RawError &error) :
	Response(client, error),
	mErrorCode(error.ErrorCode),
	mResourceId(error.ResourceId),
	mMajorOpcode(error.MajorOpcode),
	mMinorOpcode(error.MinorOpcode)
{
}

RawResponsePtr Error::Serialize(const Client &client) const
{
	return SerializeError(client);
}

unique_ptr<RawError> Error::SerializeError(const Client &client) const
{
	auto raw = make_unique<RawError>();

	raw->Type = GetType();
	raw->SequenceNumberPart = uint16_t(GetSequenceNumber());
	raw->ErrorCode = mErrorCode;
	raw->ResourceId = mResourceId;
	raw->MajorOpcode = mMajorOpcode;
	raw->MinorOpcode = mMinorOpcode;

	return raw;
}
