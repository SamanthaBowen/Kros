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

/*
namespace
{
	struct Header
	{
		uint8_t ByteOrder;
		uint8_t Pad0;
		Version Version;
		uint16_t AuthenticationProtocolLength;
		uint16_t AuthenticationDataLength;
		uint8_t Pad1[2];
	};
}

SetupRequest::SetupRequest(const function<void(void*, size_t)> &read)
{
	Header header;
	read(&header, sizeof(header));

	switch (header.ByteOrder)
	{
		case 'B':
			mData.ByteOrder = boost::endian::order::big;
			break;
		case 'l':
			mData.ByteOrder = boost::endian::order::little;
			break;
	}

	mData.Pad0 = header.Pad0;
	mData.Version = header.Version;
	const size_t protocolLength = header.AuthenticationProtocolLength;
	const size_t dataLength = header.AuthenticationDataLength;
	mData.Pad1[0] = header.Pad1[0];
	mData.Pad1[1] = header.Pad1[1];

	const size_t additionalLength =
		divRoundUp(protocolLength + dataLength, 4)*4;
	const size_t extraLength = additionalLength - protocolLength - dataLength;

	unique_ptr<char[]> additional(new char[additionalLength]);
	read(additional.get(), additionalLength);

	mData.AuthenticationProtocol = string(additional.get(), protocolLength);
	mData.AuthenticationData = string(additional.get() + protocolLength, dataLength);
	mData.Extra = unique_ptr<char[]>(new char[extraLength]);

	memcpy(mData.Extra.get(), additional.get() + protocolLength + dataLength, extraLength);

	for (size_t i = 0; i < additionalLength; ++i)
		additional[i] = 0;
}

void SetupRequest::Write(const function<void(const void*, size_t)> &write)
{
	Header header;

	switch (mData.ByteOrder)
	{
		case boost::endian::order::big:
			header.ByteOrder = 'B';
			break;
		case boost::endian::order::little:
			header.ByteOrder = 'l';
			break;
		default:
			throw logic_error("Invalid Enum Value");
	}

	header.Pad0 = mData.Pad0;
	header.Version = mData.Version;
	header.AuthenticationProtocolLength = mData.AuthenticationProtocol.length();
	header.AuthenticationDataLength = mData.AuthenticationData.length();
	header.Pad1[0] = mData.Pad1[0];
	header.Pad1[1] = mData.Pad1[1];

	write(&header, sizeof(header));

	const size_t protocolLength = header.AuthenticationProtocolLength;
	const size_t dataLength = header.AuthenticationDataLength;

	const size_t additionalLength =
		divRoundUp(protocolLength + dataLength, 4)*4 - protocolLength - dataLength;
	const size_t extraLength = additionalLength - protocolLength - dataLength;

	write(mData.AuthenticationProtocol.c_str(), protocolLength);
	write(mData.AuthenticationData.c_str(), dataLength);
	write(mData.Extra.get(), extraLength);
}
*/

SetupRequest::~SetupRequest()
{
	for (size_t i = 0; i < mData.AuthenticationData.length(); ++i)
		mData.AuthenticationData[i] = 0;
}

size_t SetupRequest::GetAdditionalBytes() const
{
	return
		divRoundUp
		(
			mData.AuthenticationProtocol.length() +
			mData.AuthenticationData.length(),
			4
		)*4;
}

namespace
{
	struct Header
	{
		SetupResult Result;
		uint8_t ReasonLength;
		Version Version;
		uint16_t AdditionalWordCount;
	};
}

SetupResponse::SetupResponse(const std::function<void(void*, size_t)> &read)
{
	Header header;
	read(&header, sizeof(header));

	mData.Result = header.Result;
	mData.Version = header.Version;
	mData.AdditionalWordCount = header.AdditionalWordCount;

	const size_t reasonLength = header.ReasonLength;
	const size_t additionalLength = 4 * mData.AdditionalWordCount;
	const size_t extraLength = additionalLength - reasonLength;

	unique_ptr<char[]> additional(new char[additionalLength]);
	read(additional.get(), additionalLength);

	mData.Reason = string(additional.get(), reasonLength);

	mData.Extra = unique_ptr<char[]>(new char[extraLength]);
	memcpy(mData.Extra.get(), additional.get() + reasonLength, extraLength);
}

/*
void SetupResponse::Write(const std::function<void(const void*, size_t)> &write)
{
	write(&mHeader, sizeof(mHeader));

	const size_t reasonLength = mHeader.ReasonLength;
	const size_t additionalLength = 4 * mHeader.AdditionalWordCount;
	const size_t extraExtraLength = additionalLength - reasonLength;

	write(mReason.c_str(), reasonLength);
	write(mExtraExtra.get(), extraExtraLength);
}
*/

SetupResponse::SetupResponse(Channel &channel)
{
	auto reason = List<string, uint8_t>(mData.Reason);

	channel.Receive
	(
		[this]() { return 4 * mData.AdditionalWordCount; },
		mData.Extra,
		(uint8_t &)(mData.Result),
		reason,
		mData.Version.Major,
		mData.Version.Minor,
		mData.AdditionalWordCount
	);
}

void SetupResponse::Write(Channel &channel)
{
	channel.Send
	(
		4 * mData.AdditionalWordCount,
		mData.Extra,
		(const uint8_t &)(mData.Result),
		List<string, uint8_t>(mData.Reason),
		mData.Version.Major,
		mData.Version.Minor,
		mData.AdditionalWordCount
	);
}

SetupResponse SetupHandler::Handle(const SetupRequest &request)
{
	// TODO: Implement.
}
