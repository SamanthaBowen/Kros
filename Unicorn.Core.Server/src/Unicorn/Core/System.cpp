#include <Unicorn/Core/detail/Local/LocalRuntime.hpp>
#include "System.hpp"


using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail::Local;

shared_ptr<LocalRuntime> System::GetCurrentSystemLocalRuntime()
{
	return System::GetCurrent()->mLocalRuntime;
}

std::shared_ptr<System> System::GetCurrent()
{
	static LocalRuntime sSystemRuntime;
	static shared_ptr<LocalRuntime> sSystemRuntimePtr(&sSystemRuntime, [](auto *p){});
	static System sSystem(sSystemRuntimePtr);
	static shared_ptr<System> sSystemPtr(&sSystem, [](auto *p){});

	return sSystemPtr;
}

System::System(const shared_ptr<LocalRuntime> &localRuntime) :
	Session({localRuntime}),
	mLocalRuntime(localRuntime)
{
	// The system is already running. So let's make that nominally true.
	mCurrentStatus = Status::Started;
}

shared_ptr<System> System::GetSystem()
{
	return static_pointer_cast<System>(shared_from_this());
}
