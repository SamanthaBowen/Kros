#include "Channel.hpp"

#include <cassert>

#include <fcntl.h>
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

#include "LocalRuntime.hpp"
#include "Unicorn/Core/Runtime.hpp"

#include <iostream>

using namespace std;
using namespace Unicorn::Core::detail;

static inline pid_t gettid()
{
	return syscall(SYS_gettid);
}

Channel::Channel()
{
	LocalRuntime &runtime = static_cast<LocalRuntime&>(Runtime::Current);
	lock_guard<mutex> lock(runtime.mSystemSocketMutex);

	pid_t tid = gettid();
	send(runtime.SystemSocketFd, &tid, sizeof(tid), 0);

	// TODO: Good POSIX error check.
	int fdsReceive[2];
	if (ancil_recv_fds(runtime.SystemSocketFd, fdsReceive, 2) < 0)
	{
		string str = strerror(errno);
		cout << "Error Receiving Channel: " << str << endl;
	}

	mFromSysFd = fdsReceive[0];
	mToSysFd = fdsReceive[1];
}
