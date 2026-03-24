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

#include "Misc.hpp"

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
	ActionSet ExportActionSet(utf8_view name)
	{
		ActionSetInfo info;
		info.Name = name;

		return
			Session::GetInstance().ExportActionSet
			(
				Id(nil_uuid(), "0.Kros.Sdk.Simulator."s + name),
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
	ActionSet File::ActionSet = ExportActionSet("File");

	InSignalAction<void> File::Save =
		ExportInSignalAction<void>(File::ActionSet, "Save");

	InSignalAction<void> File::SaveAs =
		ExportInSignalAction<void>(File::ActionSet, "Save As");

	ActionSet View::ActionSet = ExportActionSet("View");

	InSignalAction<void> View::ResetZoom =
		ExportInSignalAction<void>(View::ActionSet, "Reset Zoom");

	InSignalAction<void> View::ZoomIn =
		ExportInSignalAction<void>(View::ActionSet, "Zoom In");

	InSignalAction<void> View::ZoomOut =
		ExportInSignalAction<void>(View::ActionSet, "Zoom Out");

	ActionSet Connect::ActionSet = ExportActionSet("Connect");

	InSignalAction<void> Connect::ShareWith =
		ExportInSignalAction<void>(Connect::ActionSet, "Share With");

	InSignalAction<void> Connect::Send =
		ExportInSignalAction<void>(Connect::ActionSet, "Send");
}
