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

	//try
	{
		NativeRuntime::Info runtimeInfo;

		runtimeInfo.Executable = NativeModule::Qnd("com.example.Test", "/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/Unicorn.Core.Client/Debug/Unicorn.Core.Client");

		auto boostAtomic = NativeModule::Qnd("org.boost.Boost.Atomic", "/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/external/boost/stage/lib/libboost_atomic.so.1.66.0");
		auto boostChrono = NativeModule::Qnd("org.boost.Boost.Chrono", "/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/external/boost/stage/lib/libboost_chrono.so.1.66.0");
		auto boostFilesystem = NativeModule::Qnd("org.boost.Boost.Filesystem", "/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/external/boost/stage/lib/libboost_filesystem.so.1.66.0");
		auto boostIostreams = NativeModule::Qnd("org.boost.Boost.Iostreams", "/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/external/boost/stage/lib/libboost_iostreams.so.1.66.0");
		auto boostLocale = NativeModule::Qnd("org.boost.Boost.Locale", "/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/external/boost/stage/lib/libboost_locale.so.1.66.0");
		auto boostSystem = NativeModule::Qnd("org.boost.Boost.System", "/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/external/boost/stage/lib/libboost_system.so.1.66.0");
		auto boostThread = NativeModule::Qnd("org.boost.Boost.Thread", "/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/external/boost/stage/lib/libboost_thread.so.1.66.0");
		auto unicornUtils = NativeModule::Qnd("0.Unicorn.Utils.C++", "/home/sam/Syncs/Common/Mythreal/Software Development/Unicorn/Unicorn.Utils/Debug/Unicorn.Utils.so");

		runtimeInfo.Libraries.insert({"libboost_atomic.so.1.66.0", boostAtomic});
		runtimeInfo.Libraries.insert({"libboost_chrono.so.1.66.0", boostChrono});
		runtimeInfo.Libraries.insert({"libboost_filesystem.so.1.66.0", boostFilesystem});
		runtimeInfo.Libraries.insert({"libboost_iostreams.so.1.66.0", boostIostreams});
		runtimeInfo.Libraries.insert({"libboost_locale.so.1.66.0", boostLocale});
		runtimeInfo.Libraries.insert({"libboost_system.so.1.66.0", boostSystem});
		runtimeInfo.Libraries.insert({"libboost_thread.so.1.66.0", boostThread});
		runtimeInfo.Libraries.insert({"Unicorn.Utils.so", unicornUtils});

		runtimeInfo.Args = { "Unicorn.Core.Client" };
		runtimeInfo.Environment = {};

		auto runtime = make_shared<NativeRuntime>(runtimeInfo);

		auto activity = shared_ptr<Activity>(new Activity({runtime}));

		System::GetCurrent()->Fork(activity);

		string str;
		cin >> str;
	}
	/*catch (PosixError &ex)
	{
		cout << ex.what() << endl;
		throw;
	}*/

	return 0;
}
