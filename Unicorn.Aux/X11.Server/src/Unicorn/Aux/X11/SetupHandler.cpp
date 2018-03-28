#include "SetupHandler.hpp"

#include "Client.hpp"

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

SetupResponse SetupHandler::Handle(Client &client, const SetupRequest &request)
{
	client.GetServerChannel().SendSetup(request);
	return SetupResponse(client.GetServerChannel());
}
