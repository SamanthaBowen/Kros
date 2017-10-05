#include "Channel.hpp"

#include <fcntl.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

extern "C"
{
	#include <ancillary.h>
}

#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "Unicorn/Core/Native/NativeRuntime.hpp"

using namespace std;
using boost::thread;

using namespace Unicorn::Utils::Posix;

using namespace Unicorn::Core::Native;
using namespace Unicorn::Core::Native::detail;

Channel::Channel(NativeRuntime *runtime, pid_t tid) :
	mRuntime(runtime),
	mTid(tid)
{
	int sysToRt[2];
	int rtToSys[2];

	try
	{
		check(pipe2(sysToRt, O_CLOEXEC));
		check(pipe2(rtToSys, O_CLOEXEC));
	}
	catch (PosixError &ex)
	{
		cout << "Error Creating Channel: " << ex.what() << endl;
		throw;
	}

	int runtimeSocket = runtime->mSocketFd;

	auto fromSysFd = sysToRt[0];
	auto toSysFd = rtToSys[1];
	mFromRtFd = rtToSys[0];
	mToRtFd = sysToRt[1];

	try
	{
		int fdsSend[2] = { fromSysFd, toSysFd };
		check(ancil_send_fds(runtimeSocket, fdsSend, 2));
	}
	catch (PosixError &ex)
	{
		cout << "Error Sending Channel to Client: " << ex.what() << endl;
		throw;
	}

	close(fromSysFd);
	close(toSysFd);
}

Channel::Channel(Channel &&other) :
	mRuntime(exchange(other.mRuntime, nullptr)),
	mTid(other.mTid),
	mFromRtFd(exchange(other.mFromRtFd, -1)),
	mToRtFd(exchange(other.mToRtFd, -1))
{
}

Channel::~Channel()
{
	if (mFromRtFd >= 0)
		close(mFromRtFd);

	if (mToRtFd >= 0)
		close(mToRtFd);
}

bool Channel::GetIsConnected() const
{
	pollfd pollInfo;
	pollInfo.fd = mToRtFd;
	pollInfo.events = POLLERR;

	check(poll(&pollInfo, 1, 0));

	return !(pollInfo.revents & POLLERR);
}
