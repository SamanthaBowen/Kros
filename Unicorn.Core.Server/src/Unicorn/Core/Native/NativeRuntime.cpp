#include "NativeRuntime.hpp"

#include <errno.h>
#include <fcntl.h>
#include <unistd.h>

#include "PosixError.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Core::Native;

static constexpr int RtFromSysFd = 3;
static constexpr int RtToSysFd = 4;

static int check(int result)
{
	if (result == -1)
		throw PosixError::GetCurrent();

	return result;
}

static int SetNoCloseOnExec(int fd)
{
	int flags = fcntl(fd, F_GETFL);

	if (flags == -1)
		return false;

	flags &= ~O_CLOEXEC;

	return fcntl(fd, F_SETFL, flags);
}

NativeRuntime::NativeRuntime(utf8 &&executablePath, vector<utf8> &&args, vector<utf8> &&environment) :
	mExecutableFd(),
	mArgs(args),
	mEnvironment(environment),
	mFromRt(),
	mToRt()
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

void NativeRuntime::Start()
{
	// Reserve file descriptors so future duplicates don't step on each other.
	auto nullFd = open("/dev/null", O_CLOEXEC);
	dup3(nullFd, RtFromSysFd, O_CLOEXEC);
	dup3(nullFd, RtToSysFd, O_CLOEXEC);

	int sysToRt[2];
	int rtToSys[2];

	pipe2(sysToRt, O_CLOEXEC);
	pipe2(rtToSys, O_CLOEXEC);

	//auto childPid = fork();

	// TODO: Error Checking

	//if (childPid == 0)
	{
		// Child

		/*close(sysToRt[1]);
		dup2(sysToRt[0], RtFromSysFd);
		close(sysToRt[0]);
		SetNoCloseOnExec(RtFromSysFd);

		close(rtToSys[0]);
		dup2(rtToSys[1], RtToSysFd);
		close(rtToSys[1]);
		SetNoCloseOnExec(RtToSysFd);
*/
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

		// TODO: This breaks when switched to fexec(mExecutableFd, args, envs). Find out why.
		check(execve("/bin/echo", const_cast<char**>(args), const_cast<char**>(envs)));

		// No need to clean up, because we either successfully executed, or we are terminating soon.
	}
	//else
	{
		// Parent

		close(sysToRt[0]);
		mToRt = sysToRt[1];

		close(rtToSys[1]);
		mFromRt = rtToSys[0];

		// TODO: Check status of child.
	}
}

NativeRuntime::~NativeRuntime()
{
	close(mExecutableFd);
}
