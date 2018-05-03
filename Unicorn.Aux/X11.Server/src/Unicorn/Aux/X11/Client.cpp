#include "Client.hpp"

#include <unistd.h>
#include <sys/socket.h>
#include <sys/un.h>
#include <X11/Xauth.h>

#include <Unicorn/Utils/unaligned.hpp>
#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "Server.hpp"
#include "MajorOpcode.hpp"
#include "Protocol/BlobReader.hpp"

using namespace std;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Utils::Posix;

using namespace Unicorn::Aux::X11;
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
						//cout << "Have: " << recvLen << "/" << len << endl;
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
	mRunning(true),
	mClientFd(fd),
	mServerFd()
{
	utf8 x0Path = "/tmp/.X11-unix/X0";

	mServerFd = socket(AF_UNIX, SOCK_STREAM, 0);
	sockaddr_un socketAddr;
	socketAddr.sun_family = AF_UNIX;
	strncpy(socketAddr.sun_path, x0Path.c_str(), sizeof(socketAddr.sun_path)/sizeof(char));

	check(connect(mServerFd, (const sockaddr*)(&socketAddr), sizeof(socketAddr)));

	mClientChannel =
		make_unique<Channel>
		(
			[this](auto b, auto s) { return TryRead(mClientFd, b, s); },
			[this](auto b, auto s) { Write(mClientFd, b, s); }
		);

	mServerChannel =
		make_unique<Channel>
		(
			[this](auto b, auto s) { return TryRead(mServerFd, b, s); },
			[this](auto b, auto s) { Write(mServerFd, b, s); }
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
	close(mServerFd);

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

	enum class ResponseType :
		uint8_t
	{
		Error = 0,
		Reply = 1,
		GenericEvent = 35, // Value from XCB source code (not headers), but it's part of the X11 protocol... so... idk.
	};

	struct ResponseHeader
	{
		ResponseType Type;
		uint8_t ErrorCode;
		uint16_t SequencePart;
	};
	static_assert(sizeof(ResponseHeader) == 4, "Wrong Size");

	struct ReplySubheader
	{
		uint32_t AdditionalWordCount;
		uint8_t Data[24];
	};
	static_assert(sizeof(ReplySubheader) == 28, "Wrong Size");

	struct ErrorSubheader
	{
		uint32_t ResourceId;
		uint16_t MinorOpcode;
		uint8_t MajorOpcode;
		uint8_t Pad[21];
		uint32_t Sequence;
	};
	static_assert(sizeof(ErrorSubheader) == 32, "Wrong Size");

	struct GenericEventSubheader
	{
		uint8_t Data[28];
		uint32_t Sequence;
	};

	struct EventSubheader
	{
		uint8_t Data[28];
	};
	static_assert(sizeof(ResponseHeader) + sizeof(EventSubheader) == 32, "Wrong Size");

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
	SetupRequest setupRequest = mClientChannel->ReceiveSetup();
	SetupResponse setupResponse = mServer->mSetupHandler.Handle(*this, setupRequest);;
	setupResponse.Write(*mClientChannel);

	if (setupResponse.GetResult() != SetupResult::Success)
	{
		cout << "Setup Failed: \"" << setupResponse.GetReason() << "\"" << endl;
		return;
	}
	else
		cout << "Setup Success" << endl;

	cout << "Running..." << endl;

	while (mRunning)
	{
		// Forward Requests
		{
			Blob<ArbitrarySize> headerBlob;

			if (mClientChannel->TryReceive(sizeof(RequestHeader), headerBlob))
			{
				auto headerBlobReader = BlobReader(headerBlob, mClientChannel->GetEndian());

				Request request;
				uint16_t wordCount;

				headerBlobReader.Read((uint8_t &)(request.MajorOpcode));
				headerBlobReader.Read(request.Data);
				headerBlobReader.Read(wordCount);

				// TODO: This doesn't seem to trigger, but program still hangs. Fix.
				if (wordCount == 0)
					cout << "BIG REQUEST WOOPS!" << endl;

				size_t additionalLength = (4*wordCount) - sizeof(RequestHeader);
				request.Additional = mClientChannel->Receive(additionalLength);

				mServer->mRequestHandler->Handle(*this, request);
			}
		}

		// Forward Responses
		{
			ResponseHeader header;

			if (TryForward(mServerFd, mClientFd, &header, sizeof(header)))
			{
				switch (header.Type)
				{
					case ResponseType::Error:
					{
						ErrorSubheader subheader;

						while (!TryForward(mServerFd, mClientFd, &subheader, sizeof(subheader)))
							;

						/*
						cout
							<< "Error: ("
							<< "error=" << int(header.ErrorCode) << ", "
							<< "resource=" << subheader.ResourceId << ", "
							<< "majop=" << int(subheader.MajorOpcode) << ", "
							<< "minop=" << subheader.MinorOpcode
							<< ")" << endl;
						*/
					}
						break;
					case ResponseType::Reply:
					{
						ReplySubheader subheader;

						while (!TryForward(mServerFd, mClientFd, &subheader, sizeof(subheader)))
							;

						/*
						cout
							<< "Reply: ("
							<< "additionalwordcount=" << int(subheader.AdditionalWordCount)
							<< ")" << endl;
						*/

						auto extraLength = 4 * subheader.AdditionalWordCount;
						unique_ptr<char[]> extra = unique_ptr<char[]>(new char[extraLength]);

						while (!TryForward(mServerFd, mClientFd, extra.get(), extraLength))
							;
					}
						break;
					case ResponseType::GenericEvent:
					{
						GenericEventSubheader subheader;

						while (!TryForward(mServerFd, mClientFd, &subheader, sizeof(subheader)))
							;

						//cout << "XGE Event" << endl;
						std::terminate();
					}
						break;
					default:
					{
						EventSubheader subheader;

						while (!TryForward(mServerFd, mClientFd, &subheader, sizeof(subheader)))
							;

						//cout << "Event" << endl;
					}
						break;
				}
			}
		}
	}
}
