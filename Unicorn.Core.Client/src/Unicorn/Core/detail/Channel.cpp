#include "Channel.hpp"

#include <cassert>

#include <fcntl.h>
#include <poll.h>
#include <sys/socket.h>
#include <sys/syscall.h>
#include <sys/types.h>
#include <unistd.h>

#include <cstring>
#include <cerrno>

extern "C"
{
	#include <ancillary.h>
}

#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "LocalRuntime.hpp"
#include "Unicorn/Core/Runtime.hpp"

#include <iostream>

using namespace std;
using namespace Unicorn::Utils::Posix;

using namespace Unicorn::Core::detail;

static inline pid_t gettid()
{
	return syscall(SYS_gettid);
}

Channel::Channel()
{
	LocalRuntime &runtime = static_cast<LocalRuntime&>(Runtime::Current);
	scoped_lock lock { runtime.mSystemSocketMutex };

	pid_t tid = gettid();
	check(send(runtime.SystemSocketFd, &tid, sizeof(tid), 0));

	int fdsReceive[2];
	check(ancil_recv_fds(runtime.SystemSocketFd, fdsReceive, 2) < 0);

	mFromSysFd = fdsReceive[0];
	mToSysFd = fdsReceive[1];
}

bool Channel::GetIsConnected() const
{
	pollfd pollInfo;
	pollInfo.fd = mToSysFd;
	pollInfo.events = POLLERR;

	check(poll(&pollInfo, 1, 0));

	return !(pollInfo.revents & POLLERR);
}

void Channel::Touch()
{
}
