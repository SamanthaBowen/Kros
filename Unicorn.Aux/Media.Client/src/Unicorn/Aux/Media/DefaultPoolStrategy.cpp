#include "DefaultPoolStrategy.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Aux::Media;

unique_ptr<PoolBase> DefaultPoolStrategy::Allocate(const poly_flyweight<MessageFormat> &format)
{
	switch (format.get().GetElement())
	{
		case Element::Control:
			return format.get().CreatePool(4, PoolExhaustionBehavior::ThrowException);
		case Element::Video:
			return format.get().CreatePool(4, PoolExhaustionBehavior::DropNew);
	}
}

void DefaultPoolStrategy::Free(unique_ptr<PoolBase> &&pool)
{
	// Doing nothing will cause the pool to be deleted since the pipe will drop the unique pointer.
}
