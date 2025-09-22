#include "Edit.hpp"

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Aux/Input/Session.hpp>

using namespace std;
using namespace boost::uuids;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Aux::Input;

namespace
{
	ActionSet ExportActionSet()
	{
		ActionSetInfo info;
		info.Name = "Edit";

		return
			Session::GetInstance().ExportActionSet
			(
				Id(nil_uuid(), "0.Kros.Sdk.Simulator.Edit"),
				move(info)
			);
	}

	template <typename T>
	Action<T> ExportAction(ActionSet actionSet, utf8 name)
	{
		ActionInfo info;
		info.Name = name;

		return actionSet.ExportAction<T>(name, move(info));
	}

	template <typename T>
	InSignalAction<T> ExportInSignalAction(ActionSet actionSet, utf8 name)
	{
		return ExportAction<shared_ptr<InSignal<T>>>(actionSet, move(name));
	}
}

namespace Kros::Sdk::Simulator::Actions
{
	ActionSet Edit::ActionSet = ExportActionSet();

	InSignalAction<void> Edit::Clipboard::Cut =
		ExportInSignalAction<void>(Edit::ActionSet, "Cut");

	InSignalAction<void> Edit::Clipboard::Copy =
		ExportInSignalAction<void>(Edit::ActionSet, "Copy");

	InSignalAction<void> Edit::Clipboard::Paste =
		ExportInSignalAction<void>(Edit::ActionSet, "Paste");
}
