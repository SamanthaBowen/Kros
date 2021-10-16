#include "TopologyHandle.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::XrUi::Scenes;

TopologyHandle::TopologyHandle(shared_ptr<void> impl) :
	mImpl(move(impl))
{
}

TopologyHandle::operator bool() const
{
	return bool(mImpl);
}

void TopologyHandle::assign(std::nullptr_t rhs)
{
	mImpl = rhs;
}

size_t TopologyHandle::hash_code() const
{
	return hash<shared_ptr<void>>()(mImpl);
}
