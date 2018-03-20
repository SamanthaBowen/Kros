#include "SetupHandler.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::X11;

namespace
{
	template <typename T, typename U>
	constexpr auto divRoundUp(T num, U den) ->
		decltype((num/den) + !!(num % den))
	{
		return (num/den) + !!(num % den);
	}
}

// TODO: Handle non-native byte order correctly.

SetupRequest::SetupRequest(const function<void(void*, size_t)> &read)
{
	read(&mHeader, sizeof(mHeader));

	const size_t protocolLength = mHeader.AuthenticationProtocolLength;
	const size_t dataLength = mHeader.AuthenticationDataLength;

	const size_t extraLength =
		divRoundUp(protocolLength + dataLength, 4)*4;
	const size_t extraExtraLength = extraLength - protocolLength - dataLength;

	unique_ptr<char[]> extra(new char[extraLength]);
	read(extra.get(), extraLength);

	mAuthenticationProtocol = utf8(extra.get(), protocolLength);
	mAuthenticationData = unique_ptr<char[]>(new char[dataLength]);
	mExtraExtra = unique_ptr<char[]>(new char[extraExtraLength]);

	memcpy(mAuthenticationData.get(), extra.get() + protocolLength, dataLength);
	memcpy(mExtraExtra.get(), extra.get() + protocolLength + dataLength, extraExtraLength);

	for (size_t i = 0; i < extraLength; ++i)
		extra[i] = 0;
}

void SetupRequest::Write(const function<void(const void*, size_t)> &write)
{
	write(&mHeader, sizeof(mHeader));

	const size_t protocolLength = mHeader.AuthenticationProtocolLength;
	const size_t dataLength = mHeader.AuthenticationDataLength;

	const size_t extraExtraLength =
		divRoundUp(protocolLength + dataLength, 4)*4 - protocolLength - dataLength;

	write(mAuthenticationProtocol.c_str(), protocolLength);
	write(mAuthenticationData.get(), dataLength);
	write(mExtraExtra.get(), extraExtraLength);
}

SetupRequest::~SetupRequest()
{
	for (size_t i = 0; i < mHeader.AuthenticationDataLength; ++i)
		mAuthenticationData[i] = 0;
}

SetupResponse::SetupResponse(const std::function<void(void*, size_t)> &read)
{
	read(&mHeader, sizeof(mHeader));

	const size_t reasonLength = mHeader.ReasonLength;
	const size_t extraLength = 4 * mHeader.ExtraWordCount;
	const size_t extraExtraLength = extraLength - reasonLength;

	unique_ptr<char[]> extra(new char[extraLength]);
	read(extra.get(), extraLength);

	mReason = string(extra.get(), reasonLength);

	mExtraExtra = unique_ptr<char[]>(new char[extraExtraLength]);
	memcpy(mExtraExtra.get(), extra.get() + reasonLength, extraExtraLength);
}

void SetupResponse::Write(const std::function<void(const void*, size_t)> &write)
{
	write(&mHeader, sizeof(mHeader));

	const size_t reasonLength = mHeader.ReasonLength;
	const size_t extraLength = 4 * mHeader.ExtraWordCount;
	const size_t extraExtraLength = extraLength - reasonLength;

	write(mReason.c_str(), reasonLength);
	write(mExtraExtra.get(), extraExtraLength);
}

SetupResponse SetupHandler::Handle(const SetupRequest &request)
{
	// TODO: Implement.
}
