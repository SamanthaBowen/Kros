#include "Runtime.hpp"

#include "detail/LocalRuntime.hpp"

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;

LocalRuntime LocalRuntime::sRuntime;
Runtime &Runtime::Current = LocalRuntime::sRuntime;
