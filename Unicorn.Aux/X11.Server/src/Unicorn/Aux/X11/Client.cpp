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
	mRunning(true),
	mClientFd(fd)
{
	mClientChannel =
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
	SetupRequest setupRequest = mClientChannel->ReceiveSetupRequest();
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
			Request request;

			if (mClientChannel->TryReceiveRequest(request))
				mServer->mRequestHandler->Handle(*this, request);
		}

		// Forward Responses
		{
			Response response;

			if (mTrueServer.TryGetUnexpectedResponse(response))
				mClientChannel->SendResponse(response);
		}
	}
}
