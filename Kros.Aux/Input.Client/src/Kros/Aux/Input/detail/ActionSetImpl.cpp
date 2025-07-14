#include "ActionSetImpl.hpp"

#include "ActionImpl.hpp"

using namespace std;
using namespace Kros::Core;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::detail;

ActionSetImpl::ActionSetImpl(Core::Id id, ActionSetInfo info) :
	Id(std::move(id)),
	Info(std::move(info))
{
}

ActionSetImpl::~ActionSetImpl()
{
}

Action<void> ActionSetImpl::GetActionImpl(utf8_view id) const
{
	return Action<void>(mActions.at(id).get());
}

Action<void> ActionSetImpl::ExportActionImpl(utf8 id, type_index type, ActionInfo &&info)
{
	auto result =
		mActions.emplace
		(
			id,
			make_unique<ActionImpl>(ActionSet(this), id, type, move(info))
		);

	if (result.second)
		return Action<void>(result.first->second.get());
	else
		throw logic_error("Action with Id already exported within Action Set.");
}
