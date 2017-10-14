#include <iostream>
#include <string>

#include <fcntl.h>
#include <signal.h>
#include <unistd.h>

#include <Unicorn/Utils/Posix/PosixError.hpp>
#include <Unicorn/Utils/Text/utf.hpp>

#include "Unicorn/Core/System.hpp"
#include "Unicorn/Core/Native/NativeRuntime.hpp"
#include "Unicorn/Core/Symbolic/Tests/CodecTest.hpp"

using namespace std;

using namespace Unicorn::Utils::Posix;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Native;
using namespace Unicorn::Core::Symbolic::Tests;

int main(int argc, char **argv, char *envp[])
{
	//TestCodecs();
	//return 0;

	// Reserve file descriptors so Native Runtime dup()s don't step on each other.
	auto nullFd = open("/dev/null", O_CLOEXEC);
	bool nullFdReserved = false;

	for (auto &reservedFd : NativeRuntime::ReservedFileDescriptors)
	{
		if (nullFd == reservedFd)
			nullFdReserved = true;

		dup3(nullFd, reservedFd, O_CLOEXEC);
	}

	if (!nullFdReserved)
		close(nullFd);

	// TODO: Replace with sigaction.
	signal(SIGPIPE, SIG_IGN);

	/*
	for (int argI = 0; argI < argc; ++argI)
		cout << "Arg " << argI << ": \"" << argv[argI] << "\"" << endl;
	*/

	vector<utf8> environment;

	char **envStr = envp;
	while (*envStr != nullptr)
		environment.emplace_back(*(envStr++));

	try
	{
		auto runtime =
			shared_ptr<NativeRuntime>
			(
				new NativeRuntime
				(
					"/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/Unicorn.Core.Client/Debug/Unicorn.Core.Client",
					{"Unicorn.Core.Client"},
					environment
				)
			);

		auto activity = shared_ptr<Activity>(new Activity({runtime}));

		System::GetCurrent()->Fork(activity);

		string str;
		cin >> str;
	}
	catch (PosixError &ex)
	{
		cout << ex.what() << endl;
		//throw;
	}

	return 0;
}
