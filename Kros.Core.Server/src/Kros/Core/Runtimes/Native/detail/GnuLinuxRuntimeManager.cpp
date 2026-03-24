/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "GnuLinuxRuntimeManager.hpp"

#include <cstdint>
#include <cstdlib>
#include <exception>

#include <sys/mman.h>
#include <sys/ptrace.h>
#include <sys/wait.h>

#include <Kros/Utils/Posix/PosixError.hpp>

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Runtimes/Native/GnuLinuxRuntimeSetup.hpp"

using namespace std;
using namespace Kros::Utils::Posix;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native;
using namespace Kros::Core::Native::detail;

namespace
{
	int MakeAnonymousFile(ContentGetAccess access)
	{
		const auto size = access.GetInfo().SizeInBytes;

		auto fd = memfd_create("Kros GNU/Linux Runtime Module", MFD_CLOEXEC);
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
				//check(ptrace(PTRACE_TRACEME, 0, nullptr, nullptr));

				// Pause before execution.
				check(raise(SIGSTOP));

				cout << "Pre-Client: Executing" << endl;

				// Execute.
				check(fexecve(executable, const_cast<char**>(args), const_cast<char**>(envs)));

				// No need to clean up arrays, because we either successfully executed, or we are terminating soon.
				terminate();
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

shared_ptr<GnuLinuxRuntimeManager> GnuLinuxRuntimeManager::GetInstance()
{
	static weak_ptr<GnuLinuxRuntimeManager> gInstance;

	if (auto instance = gInstance.lock())
		return instance;
	else
	{
		instance = shared_ptr<GnuLinuxRuntimeManager>(new GnuLinuxRuntimeManager());
		gInstance = instance;
		return instance;
	}
}

GnuLinuxRuntimeManager::GnuLinuxRuntimeManager() :
	mSystemSocket(this)
{
}

shared_ptr<GnuLinuxRuntime> GnuLinuxRuntimeManager::CreateRuntime(GnuLinuxRuntimeSetup setup)
{
	auto runtime = shared_ptr<GnuLinuxRuntime>(new GnuLinuxRuntime(shared_from_this()));
	auto pid = ForkPreExec(move(setup));

	// Associate PID/TGID with Linux Runtime instance.
	mRuntimesById.emplace(pid, runtime);

	runtime->Initialize(pid);

	return runtime;
}

shared_ptr<LinuxRuntime> GnuLinuxRuntimeManager::TryGetRuntimeByPid(pid_t pid)
{
	auto iter = mRuntimesById.find(pid);

	if (iter != mRuntimesById.end())
		return iter->second.lock();
	else
		return nullptr;
}

void GnuLinuxRuntimeManager::ReleasePid(pid_t pid)
{
	mRuntimesById.erase(pid);
	waitpid(pid, nullptr, 0);
}
