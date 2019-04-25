#include "Generic.hpp"

#include <boost/uuid/nil_generator.hpp>

#include "Unicorn/Aux/Input/Session.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::uuids;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;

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
				Id(nil_uuid(), "0.Unicorn.Aux.Input." + name),
				move(info)
			);
	}

	template <typename T>
	StateComponent<T> ExportGenericStateComponent(utf8 name)
	{
		return ExportGenericComponent<shared_ptr<State<T>>>(name);
	}
}

namespace Unicorn::Aux::Input::Components
{
	Component Generic::Trackpad = ExportGenericComponent<void>("Trackpad");
	Component Generic::Trigger = ExportGenericComponent<void>("Trigger");
	Component Generic::System = ExportGenericComponent<void>("SystemButton");
	Component Generic::Menu = ExportGenericComponent<void>("MenuButton");
	Component Generic::Grip = ExportGenericComponent<void>("Grip");

	StateComponent<const bool> Generic::Touch = ExportGenericStateComponent<const bool>("Touch");
	StateComponent<const optional<vec2>> Generic::TouchTrack = ExportGenericStateComponent<const optional<vec2>>("TouchTrack");
	StateComponent<const double> Generic::Press = ExportGenericStateComponent<const double>("Press");
	StateComponent<const bool> Generic::Click = ExportGenericStateComponent<const bool>("Click");
}
