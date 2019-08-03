#include "Text.hpp"

#include <boost/uuid/nil_generator.hpp>
#include <Unicorn/Aux/Input/Session.hpp>

using namespace std;
using namespace boost::uuids;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Xr::Widgets;

namespace
{
	ActionSet ExportActionSet()
	{
		ActionSetInfo info;
		info.Name = "Text";

		return
			Session::GetInstance().ExportActionSet
			(
				Id(nil_uuid(), "0.Unicorn.Xr.Input.Text"),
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
	OutSignalAction<T> ExportOutSignalAction(ActionSet actionSet, utf8 name)
	{
		return ExportAction<shared_ptr<OutSignal<T>>>(actionSet, move(name));
	}

	template <typename T>
	InSignalAction<T> ExportInSignalAction(ActionSet actionSet, utf8 name)
	{
		return ExportAction<shared_ptr<InSignal<T>>>(actionSet, move(name));
	}
}

namespace Unicorn::Xr::Input::Actions
{
	ActionSet Text::ActionSet = ExportActionSet();

	OutSignalAction<shared_ptr<const TextCaret>> Text::PrimaryCaretCreated =
		ExportOutSignalAction<shared_ptr<const TextCaret>>(Text::ActionSet, "PrimaryCaretCreated");

	InSignalAction<CaretOperation<void>> Text::Caret::Remove =
		ExportInSignalAction<CaretOperation<void>>(Text::ActionSet, "CaretRemove");

	InSignalAction<CaretOperation<any_text_iterator>> Text::Caret::Move =
		ExportInSignalAction<CaretOperation<any_text_iterator>>(Text::ActionSet, "CaretMove");

	InSignalAction<CaretOperation<any_text>> Text::Caret::Insert =
		ExportInSignalAction<CaretOperation<any_text>>(Text::ActionSet, "CaretInsert");

	InSignalAction<CaretOperation<any_text_iterator>> Text::Caret::Erase =
		ExportInSignalAction<CaretOperation<any_text_iterator>>(Text::ActionSet, "CaretErase");

	InSignalAction<CaretOperation<void>> Text::Caret::StartSelection =
		ExportInSignalAction<CaretOperation<void>>(Text::ActionSet, "CaretStartSelection");

	InSignalAction<CaretOperation<void>> Text::Caret::StopSelection =
		ExportInSignalAction<CaretOperation<void>>(Text::ActionSet, "CaretStopSelection");
}
