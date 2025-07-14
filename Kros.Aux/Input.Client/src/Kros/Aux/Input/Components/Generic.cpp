#include "Generic.hpp"

#include <boost/uuid/nil_generator.hpp>

#include "Kros/Aux/Input/Session.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::uuids;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Aux::Input;

namespace
{
	using vec2 = vec<double, 2>;

	template <typename T>
	Component<T> ExportGenericComponent(utf8 name)
	{
		ComponentInfo info;
		info.Name = name;

		return
			Session::GetInstance().ExportComponent<T>
			(
				Id(nil_uuid(), "0.Kros.Aux.Input." + name),
				move(info)
			);
	}

	template <typename T>
	VariableComponent<T> ExportGenericVariableComponent(utf8 name)
	{
		return ExportGenericComponent<shared_ptr<Variable<T>>>(name);
	}
}

namespace Kros::Aux::Input::Components
{
	Component Generic::Trackpad = ExportGenericComponent<void>("Trackpad");
	Component Generic::Trigger = ExportGenericComponent<void>("Trigger");
	Component Generic::System = ExportGenericComponent<void>("SystemButton");
	Component Generic::Menu = ExportGenericComponent<void>("MenuButton");
	Component Generic::Grip = ExportGenericComponent<void>("Grip");

	VariableComponent<const bool> Generic::Touch = ExportGenericVariableComponent<const bool>("Touch");
	VariableComponent<const optional<vec2>> Generic::TouchTrack = ExportGenericVariableComponent<const optional<vec2>>("TouchTrack");
	VariableComponent<const double> Generic::Press = ExportGenericVariableComponent<const double>("Press");
	VariableComponent<const bool> Generic::Click = ExportGenericVariableComponent<const bool>("Click");
}
