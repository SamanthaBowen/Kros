#include "GnuLinuxRuntime.hpp"

#include "Kros/Core/Domain.hpp"
#include "Kros/Core/Runtimes/Native/GnuLinuxRuntimeSetup.hpp"

#include "GnuLinuxFailureExit.hpp"
#include "GnuLinuxRuntimeManager.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Core::detail;
using namespace Kros::Core::Native::detail;

shared_ptr<GnuLinuxRuntime> GnuLinuxRuntime::Create(GnuLinuxRuntimeSetup setup)
{
	return GnuLinuxRuntimeManager::GetInstance()->CreateRuntime(move(setup));
}

shared_ptr<LinuxRuntime> GnuLinuxRuntime::CreateFromFork(pid_t pid)
{
	auto runtime = shared_ptr<GnuLinuxRuntime>(new GnuLinuxRuntime(GetManager()));
	runtime->LinuxRuntime::Initialize(pid);

	return runtime;
}

GnuLinuxRuntime::GnuLinuxRuntime(shared_ptr<GnuLinuxRuntimeManager> manager) :
	LinuxRuntime(move(manager))
{
}

StopReason GnuLinuxRuntime::InterpretExitCode(int exitCode) const
{
	if (exitCode == 0)
		return SuccessfulExitReason {};
	else
		return make_exception_ptr(GnuLinuxFailureExit(exitCode));
}
