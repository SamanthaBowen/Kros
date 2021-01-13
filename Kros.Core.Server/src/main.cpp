#include <iostream>
#include <string>

#include <fcntl.h>
#include <signal.h>
#include <unistd.h>

#include <Kros/Utils/Posix/PosixError.hpp>
#include <Kros/Utils/Text/utf.hpp>

#include "Kros/Core/System.hpp"
#include "Kros/Core/Native/NativeRuntime.hpp"
#include "Kros/Core/Symbolic/Tests/CodecTest.hpp"

using namespace std;

using namespace Kros::Utils;
using namespace Kros::Utils::Posix;
using namespace Kros::Utils::Text;

using namespace Kros::Core;
using namespace Kros::Core::Native;
using namespace Kros::Core::Symbolic::Tests;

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

		runtimeInfo.Executable = NativeModule::Qnd("com.example.Test", "/home/sam/Syncs/Common/Mythreal/Software Development/Kros/Kros.Core.Client/Debug/Kros.Core.Client");

		auto nilUuid = boost::uuids::nil_uuid();

		runtimeInfo.LibraryIds.insert({"libboost_atomic.so.1.66.0", Id(nilUuid, "org.boost.Boost.Atomic")});
		runtimeInfo.LibraryIds.insert({"libboost_chrono.so.1.66.0", Id(nilUuid, "org.boost.Boost.Chrono")});
		runtimeInfo.LibraryIds.insert({"libboost_filesystem.so.1.66.0", Id(nilUuid, "org.boost.Boost.Filesystem")});
		runtimeInfo.LibraryIds.insert({"libboost_iostreams.so.1.66.0", Id(nilUuid, "org.boost.Boost.Iostreams")});
		runtimeInfo.LibraryIds.insert({"libboost_locale.so.1.66.0", Id(nilUuid, "org.boost.Boost.Locale")});
		runtimeInfo.LibraryIds.insert({"libboost_system.so.1.66.0", Id(nilUuid, "org.boost.Boost.System")});
		runtimeInfo.LibraryIds.insert({"libboost_thread.so.1.66.0", Id(nilUuid, "org.boost.Boost.Thread")});
		runtimeInfo.LibraryIds.insert({"Kros.Utils.so", Id(nilUuid, "0.Kros.Utils.C++")});

		runtimeInfo.Args = { "Kros.Core.Client" };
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
