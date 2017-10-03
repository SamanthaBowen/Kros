#include "LocalNativeRuntime.hpp"

using namespace std;
using namespace Unicorn::Core::detail::Local;

void LocalNativeRuntime::HandleStart()
{
	throw logic_error("Internal Unicorn Error: Start should not be called on System's Chicken-and-Egg Runtime.");
}

void LocalNativeRuntime::HandleStop()
{
}
