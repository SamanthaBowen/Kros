#include "UnknownError.hpp"

using namespace std;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

UnknownError::UnknownError(const Client &client, const RawError &error) :
	Error(client, error),
	mPad0(error.Pad0),
	mPad1(error.Pad1)
{
}

unique_ptr<RawError> UnknownError::SerializeError(const Client &client) const
{
	auto rawError = Error::SerializeError(client);

	rawError->Pad0 = mPad0;
	rawError->Pad1 = mPad1;

	return rawError;
}
