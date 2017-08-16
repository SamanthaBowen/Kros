#include "LocalRuntime.hpp"

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;

thread_local Channel LocalRuntime::tChannel;
