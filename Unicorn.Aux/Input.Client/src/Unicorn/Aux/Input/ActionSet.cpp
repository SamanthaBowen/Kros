#include "ActionSet.hpp"

#include "detail/ActionSetImpl.hpp"

using namespace std;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;

ActionSet::ActionSet(detail::ActionSetImpl *impl) :
	mImpl(impl)
{
}

const Id &ActionSet::GetId() const
{
	return mImpl->Id;
}

const ActionSetInfo &ActionSet::GetInfo() const
{
	return mImpl->Info;
}

Action<void> ActionSet::GetActionImpl(utf8_view id) const
{
	return mImpl->GetActionImpl(id);
}

Action<void> ActionSet::ExportActionImpl(utf8 id, type_index type, ActionInfo &&info) const
{
	return mImpl->ExportActionImpl(move(id), type, move(info));
}
