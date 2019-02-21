#include "DefaultPoolStrategy.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

unique_ptr<PoolBase> DefaultPoolStrategy::Allocate(const poly_flyweight<MessageFormat> &format)
{
	return format.get().CreatePool(4);
}

void DefaultPoolStrategy::Free(unique_ptr<PoolBase> &&pool)
{
	// Doing nothing will cause the pool to be deleted since the pipe will drop the unique pointer.
}
