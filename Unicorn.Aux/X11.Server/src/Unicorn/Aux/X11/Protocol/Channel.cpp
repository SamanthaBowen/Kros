#include "Channel.hpp"

#include <Unicorn/Utils/Math/Functions.hpp>

#include "BlobReader.hpp"
#include "BlobWriter.hpp"
#include "../SetupHandler.hpp"
#include "SetupRequest.hpp"
#include "Request.hpp"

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
	mEndian(order::native),
	mRequestSequenceNumber(0)
{
}

Blob<ArbitrarySize> Channel::Receive(size_t messageSize)
{
	//cout << "Receiving " << messageSize << " bytes... " << flush;

	vector<char> data;
	data.resize(messageSize);

	while (!mTryRead(data.data(), messageSize))
		;

	//cout << "done!" << endl;

	return Blob<ArbitrarySize>(move(data));
}

template <size_t Size>
Blob<Size> Channel::Receive()
{
	Blob<Size> blob;

	while (!mTryRead(blob.data(), Size))
		;

	return blob;
}

bool Channel::TryReceive(size_t messageSize, Blob<ArbitrarySize> &out)
{
	vector<char> data;
	data.resize(messageSize);

	if (mTryRead(data.data(), messageSize))
	{
		out = Blob<ArbitrarySize>(move(data));
		return true;
	}
	else
		return false;
}

void Channel::Send(const Blob<ArbitrarySize> &blob)
{
	//cout << "Sending " << blob.size() << " bytes... " << flush;
	mWrite(blob.data(), blob.size());
	//cout << "done!" << endl;
}

namespace
{
	void Read(BlobReader &reader, order &in)
	{
		char order;

		reader.Read(order);

		switch (order)
		{
			case 'B':
				in = order::big;
				break;
			case 'l':
				in = order::little;
				break;
			default:
				in = order::native;
				break;
		}
	}

	void Write(BlobWriter &writer, order out)
	{
		switch (out)
		{
			case order::big:
				writer.Write('B');
				return;
			case order::little:
				writer.Write('l');
				return;
		}

		// TODO: Error.
	}
}

/*
	X11 Format:
		uint8 ByteOrder
		uint8 Pad0
		uint16 Version.Major
		uint16 Version.Minor
		string8 (len: uint16) AuthenticationProtocol
		string8 (len: uint16) AuthenticationData
		uint8[2] Pad1
*/

SetupRequest Channel::ReceiveSetupRequest()
{
	SetupRequest setupRequest;
	auto msg0Reader = BlobReader(Receive(1 + 1 + 2 + 2 + 2 + 2 + 2), mEndian);

	Read(msg0Reader, setupRequest.mData.ByteOrder);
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
		auto msg1Reader = BlobReader(Receive(msg1Size), mEndian);

		const auto extraSize = msg1Size - (authProtocolLen + authDataLen);

		string &authProtocol = setupRequest.mData.AuthenticationProtocol;
		string &authData = setupRequest.mData.AuthenticationData;
		Blob<ArbitrarySize> &extra = setupRequest.mData.Extra;

		authProtocol.resize(authProtocolLen);
		authData.resize(authDataLen);

		msg1Reader.Read(array_proxy(authProtocol.data(), authProtocolLen));
		msg1Reader.Read(array_proxy(authData.data(), authDataLen));
		msg1Reader.Read(extra, extraSize);
	}

	return setupRequest;
}

void Channel::SendSetupRequest(const SetupRequest &setupRequest)
{
	mEndian = setupRequest.mData.ByteOrder;

	auto blobWriter = BlobWriter(mEndian);

	const uint16_t authProtocolLen = setupRequest.mData.AuthenticationProtocol.size();
	const uint16_t authDataLen = setupRequest.mData.AuthenticationData.size();

	Write(blobWriter, setupRequest.mData.ByteOrder);
	blobWriter.Write(setupRequest.mData.Pad0);
	blobWriter.Write(setupRequest.mData.Version.Major);
	blobWriter.Write(setupRequest.mData.Version.Minor);
	blobWriter.Write(authProtocolLen);
	blobWriter.Write(authDataLen);
	blobWriter.Write(setupRequest.mData.Pad1);

	blobWriter.Write(array_view(setupRequest.mData.AuthenticationProtocol.data(), authProtocolLen));
	blobWriter.Write(array_view(setupRequest.mData.AuthenticationData.data(), authDataLen));
	blobWriter.Write(array_view(setupRequest.mData.Extra.data(), setupRequest.mData.Extra.size()));

	Send(blobWriter.Build());
}

/*
	Request X11 Format:
		MajorOpcode MajorOpcode
		uint8 Data0
		uint16 WordCount
		? Additional
*/

bool Channel::TryReceiveRequest(Request &request)
{
	// TODO: 4 instead of ArbitrarySize.
	Blob<ArbitrarySize> header;

	if (TryReceive(4, header))
	{
		auto headerReader = BlobReader(header, GetEndian());

		uint16_t wordCount;

		headerReader.Read((uint8_t &)(request.mMajorOpcode));
		headerReader.Read(request.mData);
		headerReader.Read(wordCount);

		// TODO: This doesn't seem to trigger, but program still hangs. Fix.
		if (wordCount == 0)
		{
			cout << "BIG REQUEST WOOPS!" << endl;
			throw logic_error("Big Requests not yet supported.");
		}

		size_t additionalLength = (4*wordCount) - header.size();
		request.mAdditional = Receive(additionalLength);

		request.mSequenceNumber = ++mRequestSequenceNumber;
		return true;
	}
	else
		return false;
}

void Channel::SendRequest(const Request &request)
{
	BlobWriter writer(GetEndian());

	writer.Write(uint8_t(request.mMajorOpcode));
	writer.Write(request.mData);
	writer.Write(uint16_t(divide_round_away(4 + request.mAdditional.size(), 4)));
	writer.Write(request.mAdditional);

	Send(writer.Build());

	if (request.mSequenceNumber)
		mRequestSequenceNumber = *(request.mSequenceNumber);
	else
		++mRequestSequenceNumber;
}

/*
	Response X11 Format:
		Header
			ResponseType Type
			uint8 Data0
			uint16 SequencePart
		Reply
			uint32 AdditionalWordCount
			uint8[24] Data
			? Additional
		Error
			uint32 ResourceId
			uint16 MinorOpcode
			uint8 MajorOpcode
			uint8[21] Pad
			uint32 Sequence
		Event
			uint8[28] Data
*/

bool Channel::TryReceiveResponse(Response &response)
{
	// TODO: 4 instead of ArbitrarySize.
	Blob<ArbitrarySize> header;

	if (TryReceive(4, header))
	{
		BlobReader headerReader(header, GetEndian());
		uint16_t sequenceNumberPart;

		headerReader.Read((uint8_t&)(response.mType));
		headerReader.Read(response.mData0);
		headerReader.Read(sequenceNumberPart);

		if (sequenceNumberPart <= mRequestSequenceNumber)
			response.mSequenceNumber = (0xffff'ffff'ffff'0000 & mRequestSequenceNumber) | sequenceNumberPart;
		else
		{
			response.mSequenceNumber =
				((0xffff'ffff'ffff'0000 & mRequestSequenceNumber) - 0x1'0000) |
				sequenceNumberPart;
		}

		Blob<28> special = Receive<28>();
		BlobReader specialReader(special, GetEndian());

		switch (response.mType)
		{
			case ResponseType::Reply:
			{
				auto &replyData = response.mDataSpecial.emplace<Response::ReplyData>();

				uint32_t additionalWordCount;

				specialReader.Read(additionalWordCount);
				specialReader.Read(replyData.Data1);
				replyData.DataAdditional = Receive(4 * additionalWordCount);
			}
				break;
			case ResponseType::Error:
			{
				auto &errorData = response.mDataSpecial.emplace<Response::ErrorData>();

				specialReader.Read(errorData.ResourceId);
				specialReader.Read(errorData.MinorOpcode);
				specialReader.Read(errorData.MajorOpcode);
				specialReader.Read(errorData.Pad0);
				specialReader.Read(errorData.Pad1);
			}
				break;
			case ResponseType::GenericEvent:
			{
				cout << "XGE Event" << endl;
				std::terminate();
			}
				break;
			default:
			{
				auto &eventData = response.mDataSpecial.emplace<Response::EventData>();

				specialReader.Read(eventData.Data1);
			}
				break;
		}

		return true;
	}
	else
		return false;
}

void Channel::SendResponse(const Response &response)
{
	BlobWriter writer(GetEndian());

	writer.Write((uint8_t&)(response.mType));
	writer.Write(response.mData0);
	writer.Write(uint16_t(response.mSequenceNumber));

	switch (response.mType)
	{
		case ResponseType::Reply:
		{
			const auto &replyData = get<Response::ReplyData>(response.mDataSpecial);

			uint32_t additionalWordCount = divide_round_away(replyData.DataAdditional.size(), 4);

			writer.Write(additionalWordCount);
			writer.Write(replyData.Data1);
			writer.Write(replyData.DataAdditional);
			// TODO: What if Additional.size() < 4*writer.Write(replyData.DataAdditional); Pad!
		}
			break;
		case ResponseType::Error:
		{
			const auto &errorData = get<Response::ErrorData>(response.mDataSpecial);

			writer.Write(errorData.ResourceId);
			writer.Write(errorData.MinorOpcode);
			writer.Write(errorData.MajorOpcode);
			writer.Write(errorData.Pad0);
			writer.Write(errorData.Pad1);
		}
			break;
		case ResponseType::GenericEvent:
		{
			cout << "XGE Event" << endl;
			std::terminate();
		}
			break;
		default:
		{
			const auto &eventData = get<Response::EventData>(response.mDataSpecial);

			writer.Write(eventData.Data1);
		}
			break;
	}

	Send(writer.Build());
}
