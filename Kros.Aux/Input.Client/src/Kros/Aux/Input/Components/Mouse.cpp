#include "Mouse.hpp"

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
	template <typename T>
	Component<T> ExportMouseComponent(utf8 name)
	{
		ComponentInfo info;
		info.Name = name;

		return
			Session::GetInstance().ExportComponent<T>
			(
				Id(nil_uuid(), "0.Kros.Aux.Input.Mouse." + name),
				move(info)
			);
	}

	template <typename T>
	VariableComponent<T> ExportMouseVariableComponent(utf8 name)
	{
		return ExportMouseComponent<shared_ptr<Variable<T>>>(name);
	}
	
	template <typename T>
	InSignalComponent<T> ExportMouseInSignalComponent(utf8 name)
	{
		return ExportMouseComponent<shared_ptr<InSignal<T>>>(name);
	}
}

namespace Kros::Aux::Input::Components::Mouse
{
	InSignalComponent<vec<double, 2>> Pointer = ExportMouseInSignalComponent<vec<double, 2>>("Pointer");

	Component PrimaryButton = ExportMouseComponent<void>("PrimaryButton");
	Component SecondaryButton = ExportMouseComponent<void>("SecondaryButton");
	Component TertiaryButton = ExportMouseComponent<void>("TertiaryButton");
	Component BackButton = ExportMouseComponent<void>("BackButton");
	Component ForwardButton = ExportMouseComponent<void>("ForwardButton");

	InSignalComponent<double> ScrollWheelVertical = ExportMouseInSignalComponent<double>("ScrollWheelVertical");
	VariableComponent<const double> ScrollWheelHorizontal = ExportMouseVariableComponent<const double>("ScrollWheelHorizontal");
}
