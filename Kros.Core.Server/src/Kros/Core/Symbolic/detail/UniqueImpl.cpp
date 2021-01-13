#include "UniqueImpl.hpp"

#include "Kros/Core/Runtime.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;

UniqueImpl::UniqueImpl(shared_ptr<Runtime> &&runtime) :
	RemoteObject(),
	mRuntime(move(runtime))
{
}
