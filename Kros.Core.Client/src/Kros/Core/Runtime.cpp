#include "Runtime.hpp"

#include "detail/LocalRuntime.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;

shared_ptr<Runtime> Runtime::GetCurrent()
{
	return LocalRuntime::GetInstance();
}
