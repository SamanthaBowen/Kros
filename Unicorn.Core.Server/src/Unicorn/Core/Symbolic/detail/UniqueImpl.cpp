#include "UniqueImpl.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

UniqueImpl::UniqueImpl(shared_ptr<Runtime> &&runtime, uint32_t halfIndex) :
	mRuntime(move(runtime)),
	mHalfIndex(halfIndex)
{
}

UniqueImpl::~UniqueImpl()
{
	// TODO: mRuntime->FreeUnique(mHalfIndex);
}
