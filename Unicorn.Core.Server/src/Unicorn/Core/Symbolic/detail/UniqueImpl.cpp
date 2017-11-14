#include "UniqueImpl.hpp"

#include "Unicorn/Core/Runtime.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

UniqueImpl::UniqueImpl(shared_ptr<Runtime> &&runtime) :
	RemoteObject(),
	mRuntime(move(runtime))
{
}
