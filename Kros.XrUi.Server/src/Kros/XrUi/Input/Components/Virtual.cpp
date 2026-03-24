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

#include "Virtual.hpp"

#include <boost/uuid/nil_generator.hpp>
#include <Kros/Aux/Input/Session.hpp>

using namespace std;
using namespace boost::uuids;
using namespace Kros::Core;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;

namespace
{
	template <typename T>
	Component<T> ExportVirtualComponent(utf8 name)
	{
		ComponentInfo info;
		info.Name = name;

		return
			Session::GetInstance().ExportComponent<T>
			(
				Id(nil_uuid(), "0.Kros.XrUi.Input.Virtual" + name),
				move(info)
			);
	}

	template <typename T>
	VariableComponent<T> ExportVirtualVariableComponent(utf8 name)
	{
		return ExportVirtualComponent<shared_ptr<Variable<T>>>(name);
	}
}

namespace Kros::XrUi::Input::Components
{
	VariableComponent<optional<utf8>> Virtual::Keyboard::Label =
		ExportVirtualVariableComponent<optional<utf8>>("Keyboard.Label");

	VariableComponent<uint8_t> Virtual::Keyboard::Level =
		ExportVirtualVariableComponent<uint8_t>("Keyboard.Level");

	VariableComponent<bool> Virtual::Keyboard::NumLocked =
		ExportVirtualVariableComponent<bool>("Keyboard.NumLocked");

	VariableComponent<bool> Virtual::Keyboard::CapsLocked =
		ExportVirtualVariableComponent<bool>("Keyboard.CapsLocked");

}
