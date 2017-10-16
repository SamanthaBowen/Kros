#include <Unicorn/Core/detail/Local/LocalRuntime.hpp>
#include "Context.hpp"

#include "System.hpp"

using namespace Unicorn::Core;

const std::shared_ptr<Context> &Context::GetCurrent()
{
	static thread_local std::shared_ptr<Context> stContextPtr = System::GetCurrentSystemLocalRuntime();

	return stContextPtr;
}
