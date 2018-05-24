#include "Client.hpp"

#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <X11/Xauth.h>

#include <Unicorn/Utils/unaligned.hpp>
#include <Unicorn/Utils/Math/Functions.hpp>
#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "Server.hpp"
#include "MajorOpcode.hpp"
#include "LowProtocol/BlobReader.hpp"
#include "LowProtocol/BlobWriter.hpp"

using namespace std;
using namespace boost::endian;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Utils::Posix;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::X11;
using namespace Unicorn::Aux::X11::LowProtocol;
using namespace Unicorn::Aux::X11::Protocol;

namespace
{
	bool TryRead(int from, void *buf, size_t len)
	{
		static bool sStuck = false;

		if (len <= 0)
			return true;

		int errorNumber = 0;

		auto recvLen = check(recv(from, buf, len, MSG_DONTWAIT | MSG_PEEK), errorNumber);

		switch (errorNumber)
		{
			case 0:
				if (recvLen >= len)
				{
					check(recv(from, buf, len, MSG_WAITALL));
					sStuck = false;
					return true;
				}
				else
				{
					if (recvLen > 0 && !sStuck)
					{
						cout << "Have: " << recvLen << "/" << len << endl;
						sStuck = true;
					}
					return false;
				}
			case EWOULDBLOCK:
				return false;
			default:
				throw PosixError(errorNumber);
		}
	}

	void Write(int to, const void *buf, size_t len)
	{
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
	mTrueServer(this),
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

		// Forward Unexpected Responses
		if (auto response = mTrueServer.TryGetUnexpectedResponse())
			SendResponse(*response);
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

	const auto additionalSize = divide_round_away(authProtocolLen + authDataLen, 4)*4;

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

	blobWriter.Write(array_view(setupResponse.mData.Reason.data(), reasonLen));

	if (setupResponse.mData.Result == SetupResult::Success)
	{
		blobWriter.Write(setupResponse.mSuccessData->ReleaseNumber);
		blobWriter.Write(setupResponse.mSuccessData->ResourceIdBase);
		blobWriter.Write(setupResponse.mSuccessData->ResourceIdMask);
		blobWriter.Write(setupResponse.mSuccessData->MotionBufferSize);
		blobWriter.Write(setupResponse.mSuccessData->VendorLength);
		blobWriter.Write(setupResponse.mSuccessData->MaxRequestWordCount);
		blobWriter.Write(setupResponse.mSuccessData->RootsCount);
		blobWriter.Write(setupResponse.mSuccessData->PixmapFormatsCount);
	}

	blobWriter.Write(array_view(setupResponse.mExtra.data(), setupResponse.mExtra.size()));

	mChannel->Send(blobWriter.Build());
}

unique_ptr<Request> Client::TryReceiveRequest()
{
	// TODO: 4 instead of ArbitrarySize.
	Blob<ArbitrarySize> header;

	if (mChannel->TryReceive(4, header))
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

		request.SequenceNumber = ++mRequestSequenceNumber;
		return mServer->Deserialize(*this, request);
	}
	else
		return nullptr;
}

void Client::SendResponse(const Response &response)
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

	mChannel->Send(writer.Build());
}
