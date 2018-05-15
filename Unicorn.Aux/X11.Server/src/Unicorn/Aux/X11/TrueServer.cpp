#include "TrueServer.hpp"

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
}

TrueServer::TrueServer() :
	mRunning(true),
	mFd(),
	mUnexpectedResponses(8)
{
	utf8 x0Path = "/tmp/.X11-unix/X0";

	mFd = socket(AF_UNIX, SOCK_STREAM, 0);
	sockaddr_un socketAddr;
	socketAddr.sun_family = AF_UNIX;
	strncpy(socketAddr.sun_path, x0Path.c_str(), sizeof(socketAddr.sun_path)/sizeof(char));

	check(connect(mFd, (const sockaddr*)(&socketAddr), sizeof(socketAddr)));

	mChannel =
		make_unique<Channel>
		(
			[this](auto b, auto s) { return TryRead(mFd, b, s); },
			[this](auto b, auto s) { Write(mFd, b, s); }
		);

	//fcntl(mFd, F_SETFD, O_NONBLOCK);
}

TrueServer::~TrueServer()
{
	mRunning = false;
	mThread.join();
	close(mFd);
}

SetupResponse TrueServer::Setup(const SetupRequest &setupRequest)
{
	mChannel->SendSetupRequest(setupRequest);

	auto response = SetupResponse(*mChannel);

	if (response.GetResult() == SetupResult::Success)
		mThread = thread(&TrueServer::HandleThread, this);

	return response;
}

void TrueServer::SendWithoutExpectingResponse(const Request &request)
{
	mChannel->SendRequest(request);
}

future<Response> TrueServer::SendExpectingResponse(const Request &request)
{
	ResponseExpectation expectation(*(request.GetSequenceNumber()));
	auto future = expectation.Promise.get_future();

	mExpectations.push(move(expectation));
	mChannel->SendRequest(request);
	return future;
}

bool TrueServer::TryGetUnexpectedResponse(Response &response)
{
	return mUnexpectedResponses.pop(response);
}

void TrueServer::HandleThread()
{
	// Reference: https://www.x.org/releases/X11R7.7/doc/xproto/x11protocol.html

	while (mRunning)
	{
		// Process Queues

		{
			auto mutableView = mExpectations.make_mutable_view();

			if (mutableView.size())
			{
				ResponseExpectation expectation(move(mutableView.front()));
				mutableView.pop();

				mInternalPromises.emplace(expectation.SequenceNumber, move(expectation.Promise));
			}
		}

		{
			Response response;

			if (mChannel->TryReceiveResponse(response))
			{
				auto sequenceNumber = response.GetSequenceNumber();

				if (mInternalPromises.count(sequenceNumber))
				{
					mInternalPromises.at(sequenceNumber).set_value(move(response));
					mInternalPromises.erase(sequenceNumber);
				}
				else
				{
					while (!mUnexpectedResponses.push(response))
						;
				}
			}
		}
	}
}
