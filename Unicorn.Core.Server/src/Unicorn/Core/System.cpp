#include "System.hpp"

#include "detail/Local/LocalNativeRuntime.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail::Local;

shared_ptr<LocalNativeRuntime> System::GetCurrentSystemLocalRuntime()
{
	static LocalNativeRuntime sSystemRuntime;
	static shared_ptr<LocalNativeRuntime> sSystemRuntimePtr(&sSystemRuntime, [](auto *p){});

	return sSystemRuntimePtr;
}

std::shared_ptr<System> System::GetCurrent()
{
	static System sSystem;
	static shared_ptr<System> sSystemPtr(&sSystem, [](auto *p){});

	return sSystemPtr;
}

System::System() :
	Session({GetCurrentSystemLocalRuntime()})
{
}

shared_ptr<System> System::GetSystem()
{
	return static_pointer_cast<System>(shared_from_this());
}
