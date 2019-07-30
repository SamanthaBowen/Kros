#include "Action.hpp"

#include "detail/ActionImpl.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;

Action<void>::Action(const detail::ActionImpl *impl) :
	mImpl(impl)
{
}

ActionSet Action<void>::GetActionSet() const
{
	return mImpl->ActionSet;
}

const utf8 &Action<void>::GetId() const
{
	return mImpl->Id;
}

type_index Action<void>::GetType() const
{
	return mImpl->Type;
}

const ActionInfo &Action<void>::GetInfo() const
{
	return mImpl->Info;
}
