#include "Channel.hpp"

#include <Unicorn/Utils/Math.hpp>

#include "MessageReader.hpp"
#include "MessageWriter.hpp"
#include "../SetupHandler.hpp"

using namespace std;
using namespace boost::endian;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Math;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::Protocol;

Channel::Channel
(
	function<bool(void *buf, size_t size)> tryRead,
	function<void(const void *buf, size_t size)> write
) :
	mTryRead(move(tryRead)),
	mWrite(move(write)),
	mEndian(order::native)
{
}

Message Channel::Receive(size_t messageSize)
{
	cout << "Receiving " << messageSize << " bytes... " << flush;

	vector<char> data;
	data.resize(messageSize);

	while (!mTryRead(data.data(), messageSize))
		;

	cout << "done!" << endl;

	return Message(move(data));
}

bool Channel::TryReceive(size_t messageSize, Message &out)
{
	vector<char> data;
	data.resize(messageSize);

	if (mTryRead(data.data(), messageSize))
	{
		out = Message(move(data));
		return true;
	}
	else
		return false;
}

void Channel::Send(const Message &message)
{
	cout << "Sending " << message.mData.size() << " bytes... " << flush;
	mWrite(message.mData.data(), message.mData.size());
	cout << "done!" << endl;
}

/*!
	X11 Format:
		uint8 ByteOrder
		uint8 Pad0
		uint16 Version.Major
		uint16 Version.Minor
		string8 (len: uint16) AuthenticationProtocol
		string8 (len: uint16) AuthenticationData
		uint8[2] Pad1
*/

SetupRequest Channel::ReceiveSetup()
{
	SetupRequest setupRequest;
	auto msg0Reader = MessageReader(Receive(1 + 1 + 2 + 2 + 2 + 2 + 2), mEndian);


	msg0Reader.Read(setupRequest.mData.ByteOrder);
	mEndian = setupRequest.mData.ByteOrder;
	msg0Reader.SetEndian(mEndian);

	uint16_t authProtocolLen;
	uint16_t authDataLen;

	msg0Reader.Read(setupRequest.mData.Pad0);
	msg0Reader.Read(setupRequest.mData.Version.Major);
	msg0Reader.Read(setupRequest.mData.Version.Minor);
	msg0Reader.Read(authProtocolLen);
	msg0Reader.Read(authDataLen);
	msg0Reader.Read(setupRequest.mData.Pad1);

	const auto msg1Size = divide_round_away(authProtocolLen + authDataLen, 4)*4;

	{
		auto msg1Reader = MessageReader(Receive(msg1Size), mEndian);

		const auto extraSize = msg1Size - (authProtocolLen + authDataLen);

		string &authProtocol = setupRequest.mData.AuthenticationProtocol;
		string &authData = setupRequest.mData.AuthenticationData;
		vector<char> &extra = setupRequest.mData.Extra;

		authProtocol.resize(authProtocolLen);
		authData.resize(authDataLen);
		extra.resize(extraSize);

		msg1Reader.Read(array_proxy(authProtocol.data(), authProtocolLen));
		msg1Reader.Read(array_proxy(authData.data(), authDataLen));
		msg1Reader.Read(array_proxy(extra.data(), extraSize));
	}

	return setupRequest;
}

void Channel::SendSetup(const SetupRequest &setupRequest)
{
	mEndian = setupRequest.mData.ByteOrder;

	auto msgWriter = MessageWriter(mEndian);

	const uint16_t authProtocolLen = setupRequest.mData.AuthenticationProtocol.size();
	const uint16_t authDataLen = setupRequest.mData.AuthenticationData.size();

	msgWriter.Write(setupRequest.mData.ByteOrder);
	msgWriter.Write(setupRequest.mData.Pad0);
	msgWriter.Write(setupRequest.mData.Version.Major);
	msgWriter.Write(setupRequest.mData.Version.Minor);
	msgWriter.Write(authProtocolLen);
	msgWriter.Write(authDataLen);
	msgWriter.Write(setupRequest.mData.Pad1);

	msgWriter.Write(array_view(setupRequest.mData.AuthenticationProtocol.data(), authProtocolLen));
	msgWriter.Write(array_view(setupRequest.mData.AuthenticationData.data(), authDataLen));
	msgWriter.Write(array_view(setupRequest.mData.Extra.data(), setupRequest.mData.Extra.size()));

	Send(msgWriter.Build());
}
