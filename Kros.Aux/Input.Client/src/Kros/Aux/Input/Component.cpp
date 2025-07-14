#include "Component.hpp"

#include "detail/ComponentImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Aux::Input;

Component<void>::Component(const detail::ComponentImpl* impl) :
	mImpl(impl)
{
}

const Id& Component<void>::GetId() const
{
	return mImpl->Id;
}

type_index Component<void>::GetType() const
{
	return mImpl->Type;
}

const ComponentInfo& Component<void>::GetInfo() const
{
	return mImpl->Info;
}
