#include "UniqueImpl.hpp"

using namespace std;

using namespace Kros::Core;
using namespace Kros::Core::Symbolic;
using namespace Kros::Core::Symbolic::detail;

UniqueImpl::UniqueImpl(RemoteReference reference) :
	RemoteObject(reference)
{
}
