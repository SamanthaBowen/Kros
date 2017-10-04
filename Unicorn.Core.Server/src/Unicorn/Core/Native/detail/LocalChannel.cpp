#include "LocalChannel.hpp"

using namespace std;
using boost::thread;

using namespace Unicorn::Core::Native;
using namespace Unicorn::Core::Native::detail;

LocalChannel::LocalChannel(NativeRuntime *runtime, pid_t tid) :
	Channel(runtime, tid)
{
	mThread = boost::thread(bind(&Channel::Run, this));
}

LocalChannel::LocalChannel(LocalChannel &&other) :
	Channel(move(other)),
	mThread(move(other.mThread))
{
}

void LocalChannel::Run()
{
	while (true)
		;

	// TODO: Handle transactions.
}
