#include "GnuLinuxRuntime.hpp"

#include <cstdint>
#include <cstdlib>
#include <exception>

#include <sys/mman.h>
#include <sys/ptrace.h>
#include <sys/wait.h>

#include <Kros/Utils/Posix/PosixError.hpp>

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/detail/Signals.hpp"

#include "GnuLinuxRuntimeSetup.hpp"
#include "GnuLinuxFailureExit.hpp"
#include "SystemSocket.hpp"

using namespace std;
using namespace Kros::Utils::Posix;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native::detail;

namespace
{
	int MakeAnonymousFile(ContentGetAccess access)
	{
		const auto size = access.GetInfo().SizeInBytes;
		
		auto fd = memfd_create("GNU/Linux Runtime Module", MFD_CLOEXEC);
		ftruncate(fd, size);
		
		auto mapped = mmap(nullptr, size, PROT_READ | PROT_WRITE, MAP_SHARED, fd, 0);
		access.GetStream()->read((char*)(mapped), size);
		munmap(mapped, size);
		
		return fd;
	}

	pid_t ForkPreExec(GnuLinuxRuntimeSetup&& setup)
	{
		// Load Executable
		const auto& currentDomain = Domain::GetCurrent();
		auto executableLocation = currentDomain->TryGetModuleEntry(move(setup.Executable)).value().Location;
		const auto executable =
			MakeAnonymousFile
			(
				Domain::GetCurrent()->GetGeneralContentProvider().Get(move(executableLocation)).value()
			);

		const auto arguments = move(setup.Arguments);
		const auto environment = move(setup.EnvironmentArguments);

		// TODO: Namespaces
		auto childPid = check(fork());

		if (childPid == 0)
		{
			// Child

			try
			{
				// Set working directory.
				check(chdir(setup.WorkingDirectory.c_str()));

				// Turn args into a null-terminated array of cstrings.
				const char** args = new const char*[arguments.size() + 1];
				size_t argI;
				for (argI = 0; argI < arguments.size(); ++argI)
					args[argI] = arguments[argI].c_str();
				args[argI] = nullptr;

				// Turn environment into a null-terminated array of cstrings.
				const char** envs = new const char*[environment.size() + 1];
				size_t envI;
				for (envI = 0; envI < environment.size(); ++envI)
					envs[envI] = environment[envI].c_str();
				envs[envI] = nullptr;

				// Trace
				check(ptrace(PTRACE_TRACEME, 0, nullptr, nullptr));

				// Pause before execution.
				check(raise(SIGSTOP));

				cout << "Executing" << endl;

				// Execute.
				check(fexecve(executable, const_cast<char**>(args), const_cast<char**>(envs)));

				// No need to clean up arrays, because we either successfully executed, or we are terminating soon.
			}
			catch (const system_error& ex)
			{
				// TODO: Transmit failure information to parent.
				terminate();
			}
		}
		else
		{
			// Parent
			check(close(executable));
			return childPid;
		}
	}
}

shared_ptr<GnuLinuxRuntime> GnuLinuxRuntime::Create(GnuLinuxRuntimeSetup setup)
{
	auto runtime = shared_ptr<GnuLinuxRuntime>(new GnuLinuxRuntime());
	runtime->Initialize(move(setup));

	return runtime;
}

shared_ptr<LinuxRuntime> GnuLinuxRuntime::CreateFromFork(pid_t pid) const
{
	auto runtime = shared_ptr<GnuLinuxRuntime>(new GnuLinuxRuntime(mSystemSocket));
	runtime->LinuxRuntime::Initialize(pid);

	return runtime;
}

GnuLinuxRuntime::GnuLinuxRuntime() :
	mSystemSocket(SystemSocket::GetInstance())
{
}

GnuLinuxRuntime::GnuLinuxRuntime(shared_ptr<SystemSocket> systemSocket) :
	mSystemSocket(move(systemSocket))
{
}

void GnuLinuxRuntime::Initialize(GnuLinuxRuntimeSetup&& setup)
{
	LinuxRuntime::Initialize(ForkPreExec(move(setup)));
}

StopReason GnuLinuxRuntime::InterpretExitCode(int exitCode) const
{
	if (exitCode == 0)
		return SuccessfulExitReason {};
	else
		return make_exception_ptr(GnuLinuxFailureExit(exitCode));
}
