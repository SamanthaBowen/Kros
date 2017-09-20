#include "System.hpp"

#include "detail/Local/LocalNativeRuntime.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail::Local;

LocalNativeRuntime System::gSystemRuntime;
std::shared_ptr<LocalNativeRuntime> System::gSystemRuntimePtr(&gSystemRuntime, [](auto *p){});
System System::gSystem;
shared_ptr<System> System::gSystemPtr(&gSystem, [](auto *p){});

System::System() :
	Session({gSystemRuntimePtr})
{
}
