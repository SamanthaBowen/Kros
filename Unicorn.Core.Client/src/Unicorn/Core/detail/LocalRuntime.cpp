#include "LocalRuntime.hpp"

#include <sys/socket.h>

using namespace std;
using namespace boost::iostreams;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;

thread_local Channel LocalRuntime::tChannel;

std::shared_ptr<LocalRuntime> LocalRuntime::GetInstance()
{
	static const shared_ptr<LocalRuntime> sRuntime(new LocalRuntime());

	return sRuntime;
}

LocalRuntime::LocalRuntime() :
	mSystemSocketStream(file_descriptor(SystemSocketFd, file_descriptor_flags::never_close_handle)),
	mSystemSocketThread(bind(&LocalRuntime::RunSystemSocketThread, this))
{
}

void LocalRuntime::RunSystemSocketThread()
{
	while (true)
	{
		{
			scoped_lock lk { mSystemSocketMutex };

			auto tid = ListenPseudoTid;
			send(SystemSocketFd, &tid, sizeof(tid), 0);

			uint8_t response;

			if (recv(SystemSocketFd, &response, sizeof(response), 0) == (sizeof(response)))
			{
				if (response > 0)
					mRemoteThreads.emplace(boost::thread(bind(&LocalRuntime::RunRemoteThread, this)));
			}
		}

		// Remove local threads that have ended.

		if (!mRemoteThreads.empty())
		{
			// Move-Remove
			boost::thread remoteThread = move(mRemoteThreads.front());
			mRemoteThreads.pop();

			// Put it back if it hasn't finished.
			// TODO: This might not work. Confirm or something.
			if (!remoteThread.try_join_for(boost::chrono::milliseconds(0)))
				mRemoteThreads.push(move(remoteThread));
		}
	}
}

void LocalRuntime::RunRemoteThread()
{
	// Attempt to force an ODR-use, in order to initialize thread local variable tChannel.
	Channel &channel = tChannel;
	channel.Touch();

	while (channel.GetIsConnected())
	{
		// TODO: Listen for evaluation requests.
	}
}
