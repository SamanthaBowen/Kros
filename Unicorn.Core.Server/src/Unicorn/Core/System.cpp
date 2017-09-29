#include "System.hpp"

#include "detail/Local/LocalNativeRuntime.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail::Local;

LocalNativeRuntime System::gSystemRuntime;
std::shared_ptr<LocalNativeRuntime> System::gSystemRuntimePtr(&gSystemRuntime, [](auto *p){});
System System::gSystem;
shared_ptr<System> System::gSystemPtr(&gSystem, [](auto *p){});

shared_ptr<Context> Context::gContextPtr(System::gSystemPtr);

System::System() :
	Session({gSystemRuntimePtr})
{
}

shared_ptr<System> System::GetSystem()
{
	return static_pointer_cast<System>(shared_from_this());
}
