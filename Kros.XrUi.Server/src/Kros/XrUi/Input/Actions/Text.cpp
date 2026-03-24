/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Text.hpp"

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Aux/Input/Session.hpp>

using namespace std;
using namespace boost::uuids;
using namespace Kros::Core;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;
using namespace Kros::XrUi::Widgets;

namespace
{
	ActionSet ExportActionSet()
	{
		ActionSetInfo info;
		info.Name = "Text";

		return
			Session::GetInstance().ExportActionSet
			(
				Id(nil_uuid(), "0.Kros.XrUi.Input.Text"),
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

namespace Kros::XrUi::Input::Actions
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
