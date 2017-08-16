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

#include "PosixError.hpp"
#include "detail/Channel.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core::Native;
using namespace Unicorn::Core::Native::detail;

static int check(int result)
{
	if (result == -1)
		throw PosixError::GetCurrent();

	return result;
}

NativeRuntime::NativeRuntime(utf8 &&executablePath, vector<utf8> &&args, vector<utf8> &&environment) :
	mExecutableFd(),
	mArgs(args),
	mEnvironment(environment),
	mPid(),
	mSocketFd(),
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
	// TODO: Close socket and Channels?
}

void NativeRuntime::Start()
{
	int socketPair[2];
	check(socketpair(AF_UNIX, SOCK_DGRAM | SOCK_NONBLOCK | SOCK_CLOEXEC , 0, socketPair));

	auto childPid = fork();

	if (childPid == 0)
	{
		// Child

		try
		{
			close(socketPair[1]);
			check(dup3(socketPair[0], SystemSocketFd, 0));
			close(socketPair[0]);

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

			check(fexecve(mExecutableFd, const_cast<char**>(args), const_cast<char**>(envs)));

			// No need to clean up arrays, because we either successfully executed, or we are terminating soon.
		}
		catch (PosixError &ex)
		{
			cout << "Exception: " << ex.what() << endl;

			close(SystemSocketFd);

			// TODO: Use IPC to send exception.
			quick_exit(1);
		}
	}
	else
	{
		// Parent

		mPid = childPid;

		close(socketPair[0]);
		mSocketFd = socketPair[1];

		mSocketThread = thread(&NativeRuntime::Run, this);
	}
}

void NativeRuntime::Run()
{
	bool running = true;

	while (running)
	{
		int status;
		waitpid(mPid, &status, WNOHANG);

		if (WIFEXITED(status))
		{
			running  = false;
			break;
		}

		int targetFds[2];

		if (recv(mSocketFd, &targetFds, 2 * sizeof(int), 0) == (2 * sizeof(int)))
		{
			cout << targetFds[0] << ", " << targetFds[1] << endl;

			// TODO: Lock mChannels.
			// TODO: Create and Add Channel.
			// TODO: Unlock mChannels.
		}

		// TODO: Shared Lock
		vector<boost::thread::id> channelsToRemove;
		channelsToRemove.reserve(mChannels->size());

		for (auto &&pair : *mChannels)
		{
			boost::thread::id id = pair.first;
			Channel &channel = pair.second;

			// TODO: This might not work. Confirm or something.
			if (channel.mThread.try_join_for(boost::chrono::milliseconds(0)))
				channelsToRemove.push_back(id);
		}

		// TODO: Remove channels.
	}
}
