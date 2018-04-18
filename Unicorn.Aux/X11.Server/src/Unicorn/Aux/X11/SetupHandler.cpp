#include "SetupHandler.hpp"

#include "Client.hpp"
#include "Protocol/MessageReader.hpp"
#include "Protocol/MessageWriter.hpp"

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

SetupRequest::~SetupRequest()
{
	for (size_t i = 0; i < mData.AuthenticationData.length(); ++i)
		mData.AuthenticationData[i] = 0;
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

/*!
	X11 Format:
		uint8 Result
		string (len: uint8) Pad0
		uint16 Version.Major
		uint16 Version.Minor
		uitn16 AdditionalWordCount
*/

SetupResponse::SetupResponse(Channel &channel)
{
	auto msg0Reader = MessageReader(channel.Receive(1 + 1 + 2 + 2 + 2), channel.GetEndian());

	uint8_t reasonLen;

	msg0Reader.Read((uint8_t &)(mData.Result));
	msg0Reader.Read(reasonLen);
	msg0Reader.Read(mData.Version.Major);
	msg0Reader.Read(mData.Version.Minor);
	msg0Reader.Read(mData.AdditionalWordCount);

	const auto additionalSize = 4 * mData.AdditionalWordCount;

	{
		auto msg1Reader = MessageReader(channel.Receive(additionalSize), channel.GetEndian());
		const auto extraSize = additionalSize - reasonLen;

		mData.Reason.resize(reasonLen);
		mData.Extra.resize(extraSize);

		msg1Reader.Read(array_proxy(mData.Reason.data(), reasonLen));
		msg1Reader.Read(array_proxy(mData.Extra.data(), extraSize));
	}
}

void SetupResponse::Write(Channel &channel)
{
	auto msgWriter = MessageWriter(channel.GetEndian());

	const uint8_t reasonLen = mData.Reason.size();

	msgWriter.Write((const uint8_t &)(mData.Result));
	msgWriter.Write(reasonLen);
	msgWriter.Write(mData.Version.Major);
	msgWriter.Write(mData.Version.Minor);
	msgWriter.Write(mData.AdditionalWordCount);

	msgWriter.Write(array_view(mData.Reason.data(), reasonLen));
	msgWriter.Write(array_view(mData.Extra.data(), mData.Extra.size()));

	channel.Send(msgWriter.Build());
}

SetupResponse SetupHandler::Handle(Client &client, const SetupRequest &request)
{
	client.GetServerChannel().SendSetup(request);
	return SetupResponse(client.GetServerChannel());
}
