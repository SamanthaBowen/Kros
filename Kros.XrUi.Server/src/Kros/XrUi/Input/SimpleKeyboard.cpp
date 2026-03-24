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

#include "SimpleKeyboard.hpp"

#include <Kros/Aux/Input/Components/Generic.hpp>
#include <Kros/Aux/Input/Components/Keyboard.hpp>

using namespace std;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Sources;

unordered_set<Component<void>> SimpleKeyboard::GetDefaultKeys()
{
	return
		{
			Keyboard::A, Keyboard::B, Keyboard::C, Keyboard::D,
			Keyboard::E, Keyboard::F, Keyboard::G, Keyboard::H,
			Keyboard::I, Keyboard::J, Keyboard::K, Keyboard::L,
			Keyboard::M, Keyboard::N, Keyboard::O, Keyboard::P,
			Keyboard::Q, Keyboard::R, Keyboard::S, Keyboard::T,
			Keyboard::U, Keyboard::V, Keyboard::W, Keyboard::X,
			Keyboard::Y, Keyboard::Z,

			Keyboard::_0, Keyboard::_1, Keyboard::_2, Keyboard::_3,
			Keyboard::_4, Keyboard::_5, Keyboard::_6, Keyboard::_7,
			Keyboard::_8, Keyboard::_9,

			Keyboard::Enter, Keyboard::Escape,
			Keyboard::Backspace, Keyboard::Tab,

			Keyboard::Space, Keyboard::Minus, Keyboard::Equals,
			Keyboard::LeftBracket, Keyboard::RightBracket, Keyboard::Backslash,
			Keyboard::Semicolon, Keyboard::Apostrophe, Keyboard::GraveAccent,
			Keyboard::Comma, Keyboard::Period, Keyboard::ForwardSlash,

			Keyboard::CapsLock,
			Keyboard::F1, Keyboard::F2, Keyboard::F3, Keyboard::F4,
			Keyboard::F5, Keyboard::F6, Keyboard::F7, Keyboard::F8,
			Keyboard::F9, Keyboard::F10, Keyboard::F11, Keyboard::F12,

			Keyboard::PrintScreen, Keyboard::ScrollLock, Keyboard::PauseBreak,

			Keyboard::Insert, Keyboard::Home, Keyboard::PageUp,
			Keyboard::Delete, Keyboard::End, Keyboard::PageDown,

			Keyboard::ArrowRight, Keyboard::ArrowLeft,
			Keyboard::ArrowDown, Keyboard::ArrowUp,

			Keyboard::NumLock, Keyboard::NumForwardSlash,
			Keyboard::NumAstrisk, Keyboard::NumMinus,
			Keyboard::Num7, Keyboard::Num8, Keyboard::Num9,
			Keyboard::Num4, Keyboard::Num5, Keyboard::Num6,
			Keyboard::Num1, Keyboard::Num2, Keyboard::Num3,
			Keyboard::Num0,
			Keyboard::NumPlus, Keyboard::NumEnter, Keyboard::NumDot,

			//Keyboard::VolumeMute, Keyboard::VolumeUp,
			//Keyboard::VolumeDown,

			Keyboard::LeftControl, Keyboard::LeftShift,
			Keyboard::LeftAlt, Keyboard::LeftOs,
			Keyboard::RightControl, Keyboard::RightShift,
			Keyboard::RightAlt, Keyboard::RightOs,
			Keyboard::Menu
		};
}

SimpleKeyboard::SimpleKeyboard(ControllerBuilder &&builder) :
	Controller(move(builder))
{
	/*
	for (auto &key : mKeys)
	{
		const auto keyComponent = key.first;

		key.second.Click->AddValueChangedHandler
		(
			[this, keyComponent](const auto oldOpt, const auto newOpt)
			{
				mKeyClickChanged(keyComponent, oldOpt.value_or(false), newOpt.value_or(false));
			}
		);
	}
	*/
}
