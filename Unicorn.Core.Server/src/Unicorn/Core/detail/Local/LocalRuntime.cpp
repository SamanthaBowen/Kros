#include "LocalRuntime.hpp"

using namespace std;
using namespace Unicorn::Core::detail::Local;

void LocalRuntime::HandleStart()
{
	throw logic_error("Internal Unicorn Error: Start should not be called on System's Chicken-and-Egg Runtime.");
}

void LocalRuntime::HandleStop()
{
}
