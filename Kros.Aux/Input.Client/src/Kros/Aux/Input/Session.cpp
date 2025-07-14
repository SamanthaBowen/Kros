#include "Session.hpp"

#include "detail/ActionSetImpl.hpp"
#include "detail/ComponentImpl.hpp"

using namespace std;
using namespace Kros::Utils;
using namespace Kros::Core;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::detail;

Session &Session::GetInstance()
{
	static Session sInstance;

	return sInstance;
}

Session::Session()
{
}

Session::~Session()
{
}

ActionSet Session::GetActionSet(const Id &id) const
{
	return ActionSet(mActionSets.at(id).get());
}

ActionSet Session::ExportActionSet(Id &&id, ActionSetInfo &&info)
{
	auto result =
		mActionSets.emplace
		(
			id,
			make_unique<ActionSetImpl>(id, move(info))
		);

	if (result.second)
		return ActionSet(result.first->second.get());
	else
		throw logic_error("Action Set with Id already exported.");
}

Component<void> Session::GetComponentImpl(const Id &id) const
{
	return Component<void>(mComponents.at(id).get());
}

Component<void> Session::ExportComponentImpl(Id &&id, type_index type, ComponentInfo &&info)
{
	auto result =
		mComponents.emplace
		(
			id,
			make_unique<ComponentImpl>(id, type, move(info))
		);

	if (result.second)
		return Component<void>(result.first->second.get());
	else
		throw logic_error("Component with Id already exported.");
}
