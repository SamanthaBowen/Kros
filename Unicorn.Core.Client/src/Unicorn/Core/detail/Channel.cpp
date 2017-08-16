#include "Channel.hpp"

#include <fcntl.h>
#include <sys/socket.h>
#include <unistd.h>

#include "LocalRuntime.hpp"
#include "Unicorn/Core/Runtime.hpp"

#include <iostream>

using namespace std;
using namespace Unicorn::Core::detail;

Channel::Channel()
{
	LocalRuntime &runtime = static_cast<LocalRuntime&>(Runtime::Current);
	lock_guard<mutex> lock(runtime.mSystemSocketMutex);

	// Reserve File Descriptors
	mFromSysFd = open("/dev/null", O_CLOEXEC);
	mToSysFd = open("/dev/null", O_CLOEXEC);
	int sysFds[2] = { mFromSysFd, mToSysFd };

	send(runtime.SystemSocketFd, sysFds, 2 * sizeof(int), 0);

	cout << "Sent?" << endl;

	// TODO: Wait
	// TODO: Receive File Descriptors
}
