#include "Runtime.hpp"

#include "detail/LocalRuntime.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::detail;

shared_ptr<Runtime> Runtime::GetCurrent()
{
	return LocalRuntime::GetInstance();
}
