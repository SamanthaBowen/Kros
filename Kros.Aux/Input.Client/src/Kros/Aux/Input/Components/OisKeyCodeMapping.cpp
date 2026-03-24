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

#include "OisKeyCodeMapping.hpp"

#include <utility>
#include "Keyboard.hpp"

using namespace std;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;

void OisKeyCodeMapping::AddMapping(OIS::KeyCode oisKeyCode, Component<void> component)
{
	oisKeyCodesByComponent.emplace(component, oisKeyCode);
	componentsByOisKeyCode.emplace(oisKeyCode, move(component));
}

OisKeyCodeMapping::OisKeyCodeMapping()
{
	// English Alphabetical
	AddMapping(OIS::KC_A, Keyboard::A);
	AddMapping(OIS::KC_B, Keyboard::B);
	AddMapping(OIS::KC_C, Keyboard::C);
	AddMapping(OIS::KC_D, Keyboard::D);
	AddMapping(OIS::KC_E, Keyboard::E);
	AddMapping(OIS::KC_F, Keyboard::F);
	AddMapping(OIS::KC_G, Keyboard::G);
	AddMapping(OIS::KC_H, Keyboard::H);
	AddMapping(OIS::KC_I, Keyboard::I);
	AddMapping(OIS::KC_J, Keyboard::J);
	AddMapping(OIS::KC_K, Keyboard::K);
	AddMapping(OIS::KC_L, Keyboard::L);
	AddMapping(OIS::KC_M, Keyboard::M);
	AddMapping(OIS::KC_N, Keyboard::N);
	AddMapping(OIS::KC_O, Keyboard::O);
	AddMapping(OIS::KC_P, Keyboard::P);
	AddMapping(OIS::KC_Q, Keyboard::Q);
	AddMapping(OIS::KC_R, Keyboard::R);
	AddMapping(OIS::KC_S, Keyboard::S);
	AddMapping(OIS::KC_T, Keyboard::T);
	AddMapping(OIS::KC_U, Keyboard::U);
	AddMapping(OIS::KC_V, Keyboard::V);
	AddMapping(OIS::KC_W, Keyboard::W);
	AddMapping(OIS::KC_X, Keyboard::X);
	AddMapping(OIS::KC_Y, Keyboard::Y);
	AddMapping(OIS::KC_Z, Keyboard::Z);

	// Decimal Digits
	AddMapping(OIS::KC_1, Keyboard::_1);
	AddMapping(OIS::KC_2, Keyboard::_2);
	AddMapping(OIS::KC_3, Keyboard::_3);
	AddMapping(OIS::KC_4, Keyboard::_4);
	AddMapping(OIS::KC_5, Keyboard::_5);
	AddMapping(OIS::KC_6, Keyboard::_6);
	AddMapping(OIS::KC_7, Keyboard::_7);
	AddMapping(OIS::KC_8, Keyboard::_8);
	AddMapping(OIS::KC_9, Keyboard::_9);
	AddMapping(OIS::KC_0, Keyboard::_0);

	// Control 0
	AddMapping(OIS::KC_RETURN, Keyboard::Enter);
	AddMapping(OIS::KC_ESCAPE, Keyboard::Escape);
	AddMapping(OIS::KC_BACK, Keyboard::Backspace);
	AddMapping(OIS::KC_TAB, Keyboard::Tab);

	// Misc Symbols
	AddMapping(OIS::KC_SPACE, Keyboard::Space);
	AddMapping(OIS::KC_MINUS, Keyboard::Minus);
	AddMapping(OIS::KC_EQUALS, Keyboard::Equals);
	AddMapping(OIS::KC_LBRACKET, Keyboard::LeftBracket);
	AddMapping(OIS::KC_RBRACKET, Keyboard::RightBracket);
	AddMapping(OIS::KC_BACKSLASH, Keyboard::Backslash);
	AddMapping(OIS::KC_SEMICOLON, Keyboard::Semicolon);
	AddMapping(OIS::KC_APOSTROPHE, Keyboard::Apostrophe);
	AddMapping(OIS::KC_GRAVE, Keyboard::GraveAccent);
	AddMapping(OIS::KC_COMMA, Keyboard::Comma);
	AddMapping(OIS::KC_PERIOD, Keyboard::Period);
	AddMapping(OIS::KC_SLASH, Keyboard::ForwardSlash);

	// Control 1 and Function Keys 0
	AddMapping(OIS::KC_CAPITAL, Keyboard::CapsLock);
	AddMapping(OIS::KC_F1, Keyboard::F1);
	AddMapping(OIS::KC_F2, Keyboard::F2);
	AddMapping(OIS::KC_F3, Keyboard::F3);
	AddMapping(OIS::KC_F4, Keyboard::F4);
	AddMapping(OIS::KC_F5, Keyboard::F5);
	AddMapping(OIS::KC_F6, Keyboard::F6);
	AddMapping(OIS::KC_F7, Keyboard::F7);
	AddMapping(OIS::KC_F8, Keyboard::F8);
	AddMapping(OIS::KC_F9, Keyboard::F9);
	AddMapping(OIS::KC_F10, Keyboard::F10);
	AddMapping(OIS::KC_F11, Keyboard::F11);
	AddMapping(OIS::KC_F12, Keyboard::F12);

	// Note: Not the same as System Request, despite OIS classification.
	AddMapping(OIS::KC_SYSRQ, Keyboard::PrintScreen);
	AddMapping(OIS::KC_SCROLL, Keyboard::ScrollLock);
	AddMapping(OIS::KC_PAUSE, Keyboard::PauseBreak);

	// Text Manipulation and Navigation Keys
	AddMapping(OIS::KC_INSERT, Keyboard::Insert);
	AddMapping(OIS::KC_HOME, Keyboard::Home);
	AddMapping(OIS::KC_PGUP, Keyboard::PageUp);
	AddMapping(OIS::KC_DELETE, Keyboard::Delete);
	AddMapping(OIS::KC_END, Keyboard::End);
	AddMapping(OIS::KC_PGDOWN, Keyboard::PageDown);

	// Arrow Keys
	AddMapping(OIS::KC_RIGHT, Keyboard::ArrowRight);
	AddMapping(OIS::KC_LEFT, Keyboard::ArrowLeft);
	AddMapping(OIS::KC_DOWN, Keyboard::ArrowDown);
	AddMapping(OIS::KC_UP, Keyboard::ArrowUp);

	// Number Keypad 0
	AddMapping(OIS::KC_NUMLOCK, Keyboard::NumLock);
	AddMapping(OIS::KC_DIVIDE, Keyboard::NumForwardSlash);
	AddMapping(OIS::KC_MULTIPLY, Keyboard::NumAstrisk);
	AddMapping(OIS::KC_SUBTRACT, Keyboard::NumMinus);
	AddMapping(OIS::KC_ADD, Keyboard::NumPlus);
	AddMapping(OIS::KC_NUMPADENTER, Keyboard::NumEnter);
	AddMapping(OIS::KC_NUMPAD1, Keyboard::Num1);
	AddMapping(OIS::KC_NUMPAD2, Keyboard::Num2);
	AddMapping(OIS::KC_NUMPAD3, Keyboard::Num3);
	AddMapping(OIS::KC_NUMPAD4, Keyboard::Num4);
	AddMapping(OIS::KC_NUMPAD5, Keyboard::Num5);
	AddMapping(OIS::KC_NUMPAD6, Keyboard::Num6);
	AddMapping(OIS::KC_NUMPAD7, Keyboard::Num7);
	AddMapping(OIS::KC_NUMPAD8, Keyboard::Num8);
	AddMapping(OIS::KC_NUMPAD9, Keyboard::Num9);
	AddMapping(OIS::KC_NUMPAD0, Keyboard::Num0);
	AddMapping(OIS::KC_DECIMAL, Keyboard::NumDot);

	AddMapping(OIS::KC_APPS, Keyboard::Menu);

	AddMapping(OIS::KC_NUMPADEQUALS, Keyboard::NumEquals);

	// Functions Keys 1
	AddMapping(OIS::KC_F13, Keyboard::F13);
	AddMapping(OIS::KC_F14, Keyboard::F14);
	AddMapping(OIS::KC_F15, Keyboard::F15);

	// Volume Keys
	AddMapping(OIS::KC_MUTE, Keyboard::VolumeMute);
	AddMapping(OIS::KC_VOLUMEUP, Keyboard::VolumeUp);
	AddMapping(OIS::KC_VOLUMEDOWN, Keyboard::VolumeDown);

	// Number Keypad 1
	AddMapping(OIS::KC_NUMPADCOMMA, Keyboard::NumComma);

	// Control
	AddMapping(OIS::KC_LCONTROL, Keyboard::LeftControl);
	AddMapping(OIS::KC_LSHIFT, Keyboard::LeftShift);
	AddMapping(OIS::KC_LMENU, Keyboard::LeftAlt);
	AddMapping(OIS::KC_LWIN, Keyboard::LeftOs);
	AddMapping(OIS::KC_RCONTROL, Keyboard::RightControl);
	AddMapping(OIS::KC_RSHIFT, Keyboard::RightShift);
	AddMapping(OIS::KC_RMENU, Keyboard::RightAlt);
	AddMapping(OIS::KC_RWIN, Keyboard::RightOs);

	// TODO: AddMapping(OIS::KC_NEXTTRACK, Keyboard::MediaNext);
	// TODO: AddMapping(OIS::KC_PREVTRACK, Keyboard::MediaPrevious);
	// TODO: AddMapping(OIS::KC_PLAYPAUSE, Keyboard::MediaPlayPause);
	// TODO: AddMapping(OIS::KC_CALCULATOR, Keyboard::Calculator);
}
