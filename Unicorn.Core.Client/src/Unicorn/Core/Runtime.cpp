#include "Runtime.hpp"

#include "detail/LocalRuntime.hpp"

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;

static LocalRuntime gRuntime;
Runtime &Runtime::Current = gRuntime;
