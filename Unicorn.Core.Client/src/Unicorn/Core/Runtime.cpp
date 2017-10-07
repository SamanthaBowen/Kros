#include "Runtime.hpp"

#include "detail/LocalRuntime.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::detail;

const shared_ptr<LocalRuntime> LocalRuntime::sRuntime(new LocalRuntime());
const shared_ptr<Runtime> &Runtime::Current = LocalRuntime::sRuntime;
