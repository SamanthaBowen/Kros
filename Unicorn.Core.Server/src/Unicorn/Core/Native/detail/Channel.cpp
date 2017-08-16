#include "Channel.hpp"

#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>

#include "Unicorn/Core/Native/NativeRuntime.hpp"

using namespace std;
using boost::thread;

using namespace Unicorn::Core::Native;
using namespace Unicorn::Core::Native::detail;

static constexpr int SystemSocketFd = NativeRuntime::ReservedFileDescriptors[0];
static constexpr int FromSystsemFd = NativeRuntime::ReservedFileDescriptors[1];
static constexpr int ToSystemFd = NativeRuntime::ReservedFileDescriptors[2];

Channel::Channel(int runtimeFromSystemFd, int runtimeToSystsemFd)
{
	int sysToRt[2];
	int rtToSys[2];

	pipe2(sysToRt, O_CLOEXEC);
	pipe2(rtToSys, O_CLOEXEC);

	auto childPid = fork();

	if (childPid == 0)
	{
		// Child

		// TODO: Move SystemSocket to reserved FD.

		close(sysToRt[1]);
		dup3(sysToRt[0], FromSystsemFd, 0);
		close(sysToRt[0]);

		close(rtToSys[0]);
		dup3(rtToSys[1], ToSystemFd, 0);
		close(rtToSys[1]);

		// Move to runtimeFromSystemFd and runtimeToSystsemFd.

		// TODO: Pass along pipe via socket.

		close(FromSystsemFd);
		close(ToSystemFd);

		quick_exit(0);
	}
	else
	{
		// Parent

		close(sysToRt[0]);
		mToRtFd = sysToRt[1];

		close(rtToSys[1]);
		mFromRtFd = rtToSys[0];

		// TODO: Check status of child.
	}

	mThread = boost::thread(bind(&Channel::Run, this));
}

Channel::~Channel()
{
	close(mToRtFd);
	close(mFromRtFd);
}

void Channel::Run()
{
	// TODO: Handle transactions.
}
