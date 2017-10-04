#include "NativeRuntime.hpp"

#include <cstdlib>
#include <vector>

#include <boost/thread/thread.hpp>

#include <errno.h>
#include <fcntl.h>
#include <iostream>
#include <sys/socket.h>
#include <sys/wait.h>
#include <unistd.h>

#include <Unicorn/Utils/Posix/PosixError.hpp>

#include "detail/Channel.hpp"

using namespace std;

using namespace Unicorn::Utils::Posix;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Native;
using namespace Unicorn::Core::Native::detail;

static constexpr int ExecutableFd = NativeRuntime::ReservedFileDescriptors[1];

NativeRuntime::NativeRuntime(utf8 &&executablePath, vector<utf8> &&args, vector<utf8> &&environment) :
	mExecutableFd(),
	mArgs(args),
	mEnvironment(environment),
	mPid(0),
	mSocketFd(),
	mRemoteThreadPipe(),
	mChannels(make_unique<decltype(mChannels)::element_type>())
{
	// If an exception is thrown, the NativeRuntime is never created and, therefore, mExecutableFd will always be correctly reserved.
	mExecutableFd =
		check
		(
			open
			(
				static_cast<const string &>(executablePath).c_str(),
				O_RDONLY | O_CLOEXEC
			)
		);
}

NativeRuntime::~NativeRuntime()
{
	close(mExecutableFd);
	// TODO: Close socket, remote thread pipe and Channels?
	// TODO: Throw exception if not stopped.
}

void NativeRuntime::HandleStart()
{
	int socketPair[2];
	check(socketpair(AF_UNIX, SOCK_DGRAM , 0, socketPair));

	auto childPid = fork();

	if (childPid == 0)
	{
		// Child

		try
		{
			close(socketPair[1]);
			check(dup3(socketPair[0], SystemSocketFd, 0));
			close(socketPair[0]);

			// For security/privacy, the executable is moved to a uninformative file descriptor.
			check(dup3(mExecutableFd, ExecutableFd, O_CLOEXEC));
			close(mExecutableFd);

			const char **args = new const char*[mArgs.size() + 1];
			size_t argI;
			for (argI = 0; argI < mArgs.size(); ++argI)
				args[argI] = static_cast<const string &>(mArgs[argI]).c_str();
			args[argI] = nullptr;

			const char **envs = new const char*[mEnvironment.size() + 1];
			size_t envI;
			for (envI = 0; envI < mEnvironment.size(); ++envI)
				envs[envI] = static_cast<const string &>(mEnvironment[envI]).c_str();
			envs[envI] = nullptr;

			check(fexecve(ExecutableFd, const_cast<char**>(args), const_cast<char**>(envs)));

			// No need to clean up arrays, because we either successfully executed, or we are terminating soon.
		}
		catch (PosixError &ex)
		{
			cout << "Exception: " << ex.what() << endl;

			close(SystemSocketFd);
			close(ExecutableFd);

			// TODO: Use IPC to send exception. Context::Evaluate(Throw(ex)).
			quick_exit(1);
		}
	}
	else
	{
		// Parent

		mPid = childPid;

		close(socketPair[0]);
		mSocketFd = socketPair[1];
		int flags = fcntl(mSocketFd, F_GETFD);
		flags |= O_NONBLOCK | O_CLOEXEC;
		check(fcntl(mSocketFd, F_SETFD, flags));

		mSocketThread = thread(&NativeRuntime::Run, this);
	}
}

void NativeRuntime::HandleStop()
{
	if (mPid != 0)
	{
		check(kill(mPid, SIGTERM));
		// TODO: Sleep for a bit.
		check(kill(mPid, SIGKILL));
	}
}

void NativeRuntime::Run()
{
	bool running = true;

	while (running)
	{
		// Check if the native process has ended.

		int status;

		if (waitpid(mPid, &status, WNOHANG) != 0)
		{
			if (WIFEXITED(status))
			{
				cout << "Client exited." << endl;

				running  = false;
				break;
			}
		}

		// Listen for new threads created by the native process.

		pid_t tid;
		auto channels = mChannels->make_mutable_view();

		if (recv(mSocketFd, &tid, sizeof(tid), 0) == (sizeof(tid)))
		{
			if (tid == ListenPseudoTid)
			{
				uint8_t response;
				promise<void> promise;

				// If any request are in the queue,
				if (mRemoteChannelRequests.pop(promise))
				{
					reponse = 1;
					send(mSocketFd, &response, sizeof(response), 0);

					if (recv(mSocketFd, &tid, sizeof(tid), 0) == (sizeof(tid)))
					{
						// TODO: Create Remote Origin Channel
					}
				}
				else
				{
					// If there are no requests, let the client know we are good.

					reponse = 0;
					send(mSocketFd, &response, sizeof(response), 0);
				}
			}
			else
			{
				Channel channel(this, tid);
				boost::thread::id id = channel.mThread.get_id();
				channels.emplace(id, std::move(channel));
			}
		}

		// Remove channels who's threads have ended.

		vector<boost::thread::id> channelsToRemove;
		channelsToRemove.reserve(channels.size());

		// Build a list of Channels that can be removed.
		for (auto &&pair : channels)
		{
			boost::thread::id id = pair.first;
			Channel &channel = pair.second;

			// TODO: This might not work. Confirm or something.
			if (channel.mThread.try_join_for(boost::chrono::milliseconds(0)))
				channelsToRemove.push_back(id);
		}

		for (auto id : channelsToRemove)
			channels.erase(id);
	}
}
