/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Client.hpp"

#include <iomanip>
#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <X11/Xauth.h>

#include <Kros/Utils/unaligned.hpp>
#include <Kros/Utils/Math/Functions.hpp>
#include <Kros/Utils/Posix/PosixError.hpp>

#include "Server.hpp"
#include "LowProtocol/BlobReader.hpp"
#include "LowProtocol/BlobWriter.hpp"
#include "Protocol/MajorOpcode.hpp"

using namespace std;
using namespace boost::endian;

using namespace Kros::Utils;
using namespace Kros::Utils::Math;
using namespace Kros::Utils::Posix;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::X11;
using namespace Kros::Aux::X11::LowProtocol;
using namespace Kros::Aux::X11::Protocol;

namespace
{
	bool TryRead(int from, void *buf, size_t len)
	{
		if (len <= 0)
			return true;

		int errorNumber = 0;

		auto recvLen = check(recv(from, buf, len, MSG_DONTWAIT | MSG_PEEK), errorNumber);

		switch (errorNumber)
		{
			case 0:
				recvLen = check(recv(from, buf, len, MSG_WAITALL));

				if (recvLen < len)
					throw logic_error("Partial Receive");

				return true;
			case EWOULDBLOCK:
				return false;
			default:
				throw PosixError(errorNumber);
		}
	}

	void Write(int to, const void *buf, size_t len)
	{
		/*
		cout << "->c[";
		cout << setfill('0');
		for (size_t i = 0; i < len; ++i)
			cout << hex << setw(2) << int(((uint8_t*)(buf))[i]) << " ";
		cout << "]" << endl;
		*/

		check(send(to, buf, len, MSG_WAITALL));
	}

	bool TryForward(int from, int to, void *buf, size_t len)
	{
		if (TryRead(from, buf, len))
		{
			Write(to, buf, len);
			return true;
		}
		else
			return false;
	}

	bool TryForward(int from, int to, size_t len)
	{
		unique_ptr<char[]> buf = unique_ptr<char[]>(new char[len]);

		auto result = TryForward(from, to, buf.get(), len);

		for (size_t i = 0; i < len; ++i)
			buf[i] = 0;
		return result;
	}
}

Client::Client(Server *server, int fd) :
	mServer(server),
	mTrueServer(mServer, this),
	mRunning(true),
	mClientFd(fd),
	mEndian(order::native),
	mRequestSequenceNumber(0)
{
	mChannel =
		make_unique<Channel>
		(
			[this](auto b, auto s) { return TryRead(mClientFd, b, s); },
			[this](auto b, auto s) { Write(mClientFd, b, s); }
		);

	//fcntl(mClientFd, F_SETFD, O_NONBLOCK);
	//fcntl(mServerFd, F_SETFD, O_NONBLOCK);
	mThread = thread(&Client::HandleThread, this);
}

Client::~Client()
{
	mRunning = false;
	mThread.join();
	close(mClientFd);

	mServer->mClients.erase(this);
}

namespace
{
	// Reference: https://cgit.freedesktop.org/xorg/proto/xproto/tree/Xproto.h

	struct RequestHeader
	{
		MajorOpcode MajorOpcode;
		uint8_t Data;
		uint16_t WordCount;
	};
	static_assert(sizeof(RequestHeader) == 4, "Wrong Size");

	struct GenericEventSubheader
	{
		uint8_t Data[28];
		uint32_t Sequence;
	};

	template <typename T, typename U>
	constexpr auto divRoundUp(T num, U den) ->
		decltype((num/den) + !!(num % den))
	{
		return (num/den) + !!(num % den);
	}
}

void Client::HandleThread()
{
	// Reference: https://www.x.org/releases/X11R7.7/doc/xproto/x11protocol.html

	// Setup Request
	cout << "Setup" << endl;
	auto setupRequest = ReceiveSetupRequest();
	auto setupResponse = mServer->mSetupHandler.Handle(*this, *setupRequest);
	SendSetupResponse(*setupResponse);

	if (setupResponse->GetResult() != SetupResult::Success)
	{
		cout << "Setup Failed: \"" << setupResponse->GetReason() << "\"" << endl;
		return;
	}
	else
		cout << "Setup Success" << endl;

	cout << "Running..." << endl;

	while (mRunning)
	{
		// Forward Requests
		if (auto request = TryReceiveRequest())
			mServer->mRequestHandler->Handle(*this, *request);

		// TODO: Shouldn't ever be called from here.
		// Forward Unexpected Responses
		HandleUnexpectedResponse();
	}
}

uint64_t Client::GuessFullSequenceNumber() const
{
	return mRequestSequenceNumber;
}

uint64_t Client::GetFullSequenceNumber(uint16_t part) const
{
	if (part <= mRequestSequenceNumber)
		return (0xffff'ffff'ffff'0000 & mRequestSequenceNumber) | part;
	else
	{
		return
			((0xffff'ffff'ffff'0000 & mRequestSequenceNumber) - 0x1'0000) |
			part;
	}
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
}

unique_ptr<SetupRequest> Client::ReceiveSetupRequest()
{
	unique_ptr<SetupRequest> setupRequest = make_unique<SetupRequest>();

	auto headerReader = BlobReader(mChannel->Receive(1 + 1 + 2 + 2 + 2 + 2 + 2), mEndian);

	Read(headerReader, setupRequest->mData.ByteOrder);
	mEndian = setupRequest->mData.ByteOrder;
	headerReader.SetEndian(mEndian);

	uint16_t authProtocolLen;
	uint16_t authDataLen;

	headerReader.Read(setupRequest->mData.Pad0);
	headerReader.Read(setupRequest->mData.Version.Major);
	headerReader.Read(setupRequest->mData.Version.Minor);
	headerReader.Read(authProtocolLen);
	headerReader.Read(authDataLen);
	headerReader.Read(setupRequest->mData.Pad1);

	const auto additionalSize = divide_round_away_from_zero(authProtocolLen + authDataLen, 4)*4;

	{
		auto additionalReader = BlobReader(mChannel->Receive(additionalSize), mEndian);

		const auto extraSize = additionalSize - (authProtocolLen + authDataLen);

		string &authProtocol = setupRequest->mData.AuthenticationProtocol;
		string &authData = setupRequest->mData.AuthenticationData;
		Blob<ArbitrarySize> &extra = setupRequest->mData.Extra;

		authProtocol.resize(authProtocolLen);
		authData.resize(authDataLen);

		additionalReader.Read(array_proxy(authProtocol.data(), authProtocolLen));
		additionalReader.Read(array_proxy(authData.data(), authDataLen));
		additionalReader.Read(extra, extraSize);
	}

	return setupRequest;
}

void Client::SendSetupResponse(const SetupResponse &setupResponse)
{
	auto blobWriter = BlobWriter(mEndian);

	const uint8_t reasonLen = setupResponse.mData.Reason.size();

	blobWriter.Write((const uint8_t &)(setupResponse.mData.Result));
	blobWriter.Write(reasonLen);
	blobWriter.Write(setupResponse.mData.Version.Major);
	blobWriter.Write(setupResponse.mData.Version.Minor);
	blobWriter.Write(setupResponse.mData.AdditionalWordCount);

	blobWriter.Write(setupResponse.mData.Reason.data(), reasonLen);

	// TODO: Setup Response should have it's own Write function?
	if (setupResponse.mData.Result == SetupResult::Success)
		setupResponse.WriteSuccessData(blobWriter);

	blobWriter.Write(array_view(setupResponse.mExtra.data(), setupResponse.mExtra.size()));

	mChannel->Send(blobWriter.Build());
}

unique_ptr<Request> Client::TryReceiveRequest()
{
	Blob<4> header;

	if (mChannel->TryReceive(header))
	{
		RawRequest request;

		auto headerReader = BlobReader(header, GetEndian());

		uint16_t wordCount;

		headerReader.Read((uint8_t &)(request.MajorOpcode));
		headerReader.Read(request.Data0);
		headerReader.Read(wordCount);

		// TODO: This doesn't seem to trigger, but program still hangs. Fix.
		if (wordCount == 0)
		{
			cout << "BIG REQUEST WOOPS!" << endl;
			throw logic_error("Big Requests not yet supported.");
		}

		size_t additionalLength = (4*wordCount) - header.size();
		request.Data1 = mChannel->Receive(additionalLength);

		/*
		if (request.MajorOpcode == MajorOpcode::GetInputFocus)
		{
			cout << "c->s[";
			cout << setfill('0') << hex;
			for (auto x = header.data(); x < header.data() + header.size(); ++x)
				cout << setw(2) << int(uint8_t(*x)) << " ";
			for (auto x = request.Data1.data(); x < request.Data1.data() + request.Data1.size(); ++x)
				cout << setw(2) << int(uint8_t(*x)) << " ";
			cout << "]" << endl;
		}
		*/

		request.SequenceNumber = ++mRequestSequenceNumber;
		return mServer->Deserialize(*this, request);
	}
	else
		return nullptr;
}

void Client::SendResponse(const Response &response)
{
	scoped_lock lock(mWriteMutex);

	BlobWriter writer(GetEndian());

	auto rawResponse = response.Serialize(*this);

	if (auto rawReplyOpt = get_if<unique_ptr<RawReply>>(&rawResponse))
	{
		const auto &rawReply = *rawReplyOpt;

		writer.Write(rawReply->Type);
		writer.Write(rawReply->Data0);
		writer.Write(rawReply->SequenceNumberPart);

		const auto data1Size = rawReply->Data1.size();
		const uint32_t additionalWordCount = divide_round_away_from_zero(max<ssize_t>(0, data1Size - 24), 4);

		writer.Write(additionalWordCount);
		writer.Write(rawReply->Data1);

		if (data1Size < 24)
			writer.WritePad(24 - data1Size);

		writer.Align(4);
	}
	else if (auto rawErrorOpt = get_if<unique_ptr<RawError>>(&rawResponse))
	{
		const auto &rawError = *rawErrorOpt;

		writer.Write(rawError->Type);
		writer.Write(rawError->ErrorCode);
		writer.Write(rawError->SequenceNumberPart);

		writer.Write(rawError->ResourceId);
		writer.Write(rawError->MinorOpcode);
		writer.Write(rawError->MajorOpcode);
		writer.Write(rawError->Pad0);
		writer.Write(rawError->Pad1);
	}
	else if (auto rawEventOpt = get_if<unique_ptr<RawEvent>>(&rawResponse))
	{
		cout << "Event: " << to_string(response.GetType()) << endl;

		const auto &rawEvent = *rawEventOpt;

		writer.Write(rawEvent->Type);
		writer.Write(rawEvent->Data0);
		writer.Write(rawEvent->SequenceNumberPartBlob);

		writer.Write(rawEvent->Data1);
	}
	else
		throw logic_error("Invalid raw reponse type.");

	const auto blob = writer.Build();

	/*
	if (dynamic_cast<const Glx::GetFBConfigs::Reply *>(&response))
	{
		cout << endl;
		cout << "s->c[";
		cout << setfill('0') << hex;
		for (auto x = blob.data(); x < blob.data() + blob.size(); ++x)
			cout << setw(2) << int(uint8_t(*x)) << " ";
		cout << "]" << endl;
	}
	*/

	mChannel->Send(blob);
}

void Client::HandleUnexpectedResponse()
{
	if (auto response = mTrueServer.TryGetUnexpectedResponse())
	{
		if (response->GetType() == ResponseType::Reply)
			cout << "Unexpected Reply" << endl;

		SendResponse(*response);
	}
}
