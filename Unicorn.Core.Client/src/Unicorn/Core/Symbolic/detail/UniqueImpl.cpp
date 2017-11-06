#include "UniqueImpl.hpp"

using namespace std;

using namespace Unicorn::Core;
using namespace Unicorn::Core::Symbolic;
using namespace Unicorn::Core::Symbolic::detail;

UniqueImpl::UniqueImpl(uint64_t index) :
	mIndex(index)
{
}

UniqueImpl::~UniqueImpl()
{
	// TODO: FreeUnique(mHalfIndex);
}
