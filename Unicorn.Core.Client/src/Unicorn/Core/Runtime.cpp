#include "Runtime.hpp"

#include "detail/LocalRuntime.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;

std::shared_ptr<Runtime> Runtime::GetCurrent()
{
	static const shared_ptr<LocalRuntime> sRuntime(new LocalRuntime());

	return sRuntime;
}
