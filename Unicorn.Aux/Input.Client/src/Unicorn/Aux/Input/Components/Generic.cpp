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
}

namespace Unicorn::Aux::Input::Components
{
	Component Generic::Trackpad = ExportGenericComponent<void>("Trackpad");
	Component Generic::Trigger = ExportGenericComponent<void>("Trigger");
	Component Generic::System = ExportGenericComponent<void>("SystemButton");
	Component Generic::Menu = ExportGenericComponent<void>("MenuButton");
	Component Generic::Grip = ExportGenericComponent<void>("Grip");

	Component<bool> Generic::Touch = ExportGenericComponent<bool>("Touch");
	Component<optional<vec<double, 2>>> Generic::TouchTrack = ExportGenericComponent<optional<vec<double, 2>>>("TouchTrack");
	Component<double> Generic::Press = ExportGenericComponent<double>("Press");
	Component<bool> Generic::Click = ExportGenericComponent<bool>("Click");
}
