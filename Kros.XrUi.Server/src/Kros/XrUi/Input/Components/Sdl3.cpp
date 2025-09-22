#include "Sdl3.hpp"

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Aux/Input/Session.hpp>

using namespace std;
using namespace boost::qvm;
using namespace boost::uuids;
using namespace Kros::Core;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;

namespace
{
	template <typename T>
	Component<T> ExportSdl3Component(utf8 name)
	{
		ComponentInfo info;
		info.Name = name;

		return
			Session::GetInstance().ExportComponent<T>
			(
				Id(nil_uuid(), "0.Kros.XrUi.Input.Sdl3" + name),
				move(info)
			);
	}

	template <typename T>
	InSignalComponent<T> ExportSdl3InSignalComponent(utf8 name)
	{
		return ExportSdl3Component<shared_ptr<InSignal<T>>>(name);
	}

	template <typename T>
	VariableComponent<T> ExportSdl3VariableComponent(utf8 name)
	{
		return ExportSdl3Component<shared_ptr<Variable<T>>>(name);
	}
}

namespace Kros::XrUi::Input::Components
{
	InSignalComponent<void> Sdl3::Keyboard::Repeat =										ExportSdl3InSignalComponent<void>("Keyboard.Repeat");
	VariableComponent<const vec<double, 2>> Sdl3::Mouse::PointerPositionInWindowSpace =		ExportSdl3VariableComponent<const vec<double, 2>>("Mouse.Pointer.PositionInWindowSpace");
}
