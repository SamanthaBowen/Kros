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

#include "Sdl3KeycodeMapping.hpp"

#include <utility>
#include "Keyboard.hpp"

using namespace std;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;

void Sdl3KeycodeMapping::AddMapping(SDL_Keycode sdlKeycode, Component<void> component)
{
	sdlKeycodesByComponent.emplace(component, sdlKeycode);
	componentsBySdlKeycode.emplace(sdlKeycode, move(component));
}

Sdl3KeycodeMapping::Sdl3KeycodeMapping()
{
	// Control 1
	AddMapping(SDLK_RETURN, Keyboard::Enter);
	AddMapping(SDLK_ESCAPE, Keyboard::Escape);
	AddMapping(SDLK_BACKSPACE, Keyboard::Backspace);
	AddMapping(SDLK_TAB, Keyboard::Tab);

	// Symbols 1
	AddMapping(SDLK_SPACE, Keyboard::Space);
	// TODO: AddMapping(SDLK_EXCLAIM, Keyboard::Exclaimation);
	// TODO: AddMapping(SDLK_DBLAPOSTROPHE, Keyboard::DoubleQuote);
	AddMapping(SDLK_HASH, Keyboard::NumberSign);
	// TODO: AddMapping(SDLK_DOLLAR, Keyboard::Dollar);
	// TODO: AddMapping(SDLK_AMPERSAND, Keyboard::Ampersand);
	AddMapping(SDLK_APOSTROPHE, Keyboard::Apostrophe);
	//AddMapping(SDLK_LEFTPAREN, Keyboard::LeftParenthesis);
	//AddMapping(SDLK_RIGHTPAREN, Keyboard::RightParenthesis);
	//AddMapping(SDLK_ASTERISK, Keyboard::Astrisk);
	//AddMapping(SDLK_PLUS, Keyboard::Plus);
	AddMapping(SDLK_COMMA, Keyboard::Comma);
	AddMapping(SDLK_MINUS, Keyboard::Minus);
	AddMapping(SDLK_PERIOD, Keyboard::Period);
	AddMapping(SDLK_SLASH, Keyboard::ForwardSlash);

	// Decimal Digits
	AddMapping(SDLK_0, Keyboard::_0);
	AddMapping(SDLK_1, Keyboard::_1);
	AddMapping(SDLK_2, Keyboard::_2);
	AddMapping(SDLK_3, Keyboard::_3);
	AddMapping(SDLK_4, Keyboard::_4);
	AddMapping(SDLK_5, Keyboard::_5);
	AddMapping(SDLK_6, Keyboard::_6);
	AddMapping(SDLK_7, Keyboard::_7);
	AddMapping(SDLK_8, Keyboard::_8);
	AddMapping(SDLK_9, Keyboard::_9);

	// Symbols 2
	//AddMapping(SDLK_COLON, Keyboard::Colon);
	AddMapping(SDLK_SEMICOLON, Keyboard::Semicolon);
	//AddMapping(SDLK_LESS,
	//AddMapping(SDLK_EQUALS,
	//AddMapping(SDLK_GREATER,
	//AddMapping(SDLK_QUESTION,
	//AddMapping(SDLK_AT,
	AddMapping(SDLK_LEFTBRACKET, Keyboard::LeftBracket);
	AddMapping(SDLK_BACKSLASH, Keyboard::Backslash);
	AddMapping(SDLK_RIGHTBRACKET, Keyboard::RightBracket);
	//AddMapping(SDLK_CARET,
	//AddMapping(SDLK_UNDERSCORE,
	AddMapping(SDLK_GRAVE, Keyboard::GraveAccent);

	// English Alphabetical
	AddMapping(SDLK_A, Keyboard::A);
	AddMapping(SDLK_B, Keyboard::B);
	AddMapping(SDLK_C, Keyboard::C);
	AddMapping(SDLK_D, Keyboard::D);
	AddMapping(SDLK_E, Keyboard::E);
	AddMapping(SDLK_F, Keyboard::F);
	AddMapping(SDLK_G, Keyboard::G);
	AddMapping(SDLK_H, Keyboard::H);
	AddMapping(SDLK_I, Keyboard::I);
	AddMapping(SDLK_J, Keyboard::J);
	AddMapping(SDLK_K, Keyboard::K);
	AddMapping(SDLK_L, Keyboard::L);
	AddMapping(SDLK_M, Keyboard::M);
	AddMapping(SDLK_N, Keyboard::N);
	AddMapping(SDLK_O, Keyboard::O);
	AddMapping(SDLK_P, Keyboard::P);
	AddMapping(SDLK_Q, Keyboard::Q);
	AddMapping(SDLK_R, Keyboard::R);
	AddMapping(SDLK_S, Keyboard::S);
	AddMapping(SDLK_T, Keyboard::T);
	AddMapping(SDLK_U, Keyboard::U);
	AddMapping(SDLK_V, Keyboard::V);
	AddMapping(SDLK_W, Keyboard::W);
	AddMapping(SDLK_X, Keyboard::X);
	AddMapping(SDLK_Y, Keyboard::Y);
	AddMapping(SDLK_Z, Keyboard::Z);

	// Symbols 3
	//AddMapping(SDLK_LEFTBRACE,
	//AddMapping(SDLK_PIPE,
	//AddMapping(SDLK_RIGHTBRACE,
	//AddMapping(SDLK_TILDE,

	// Control 2
	AddMapping(SDLK_DELETE, Keyboard::Delete);

	//AddMapping(SDLK_PLUSMINUS,

	// Control 3
	AddMapping(SDLK_CAPSLOCK, Keyboard::CapsLock);

	// Function Keys 1
	AddMapping(SDLK_F1, Keyboard::F1);
	AddMapping(SDLK_F2, Keyboard::F2);
	AddMapping(SDLK_F3, Keyboard::F3);
	AddMapping(SDLK_F4, Keyboard::F4);
	AddMapping(SDLK_F5, Keyboard::F5);
	AddMapping(SDLK_F6, Keyboard::F6);
	AddMapping(SDLK_F7, Keyboard::F7);
	AddMapping(SDLK_F8, Keyboard::F8);
	AddMapping(SDLK_F9, Keyboard::F9);
	AddMapping(SDLK_F10, Keyboard::F10);
	AddMapping(SDLK_F11, Keyboard::F11);
	AddMapping(SDLK_F12, Keyboard::F12);

	// Control 4
	AddMapping(SDLK_PRINTSCREEN, Keyboard::PrintScreen);
	AddMapping(SDLK_SCROLLLOCK, Keyboard::ScrollLock);
	AddMapping(SDLK_PAUSE, Keyboard::PauseBreak);

	// Text
	AddMapping(SDLK_INSERT, Keyboard::Insert);
	AddMapping(SDLK_HOME, Keyboard::Home);
	AddMapping(SDLK_PAGEUP, Keyboard::PageUp);
	AddMapping(SDLK_END, Keyboard::End);
	AddMapping(SDLK_PAGEDOWN, Keyboard::PageDown);
	AddMapping(SDLK_RIGHT, Keyboard::ArrowRight);
	AddMapping(SDLK_LEFT, Keyboard::ArrowLeft);
	AddMapping(SDLK_DOWN, Keyboard::ArrowDown);
	AddMapping(SDLK_UP, Keyboard::ArrowUp);

	// Control 5
	//AddMapping(SDLK_NUMLOCKCLEAR,

	// Numpad 1
	AddMapping(SDLK_KP_DIVIDE, Keyboard::NumForwardSlash);
	AddMapping(SDLK_KP_MULTIPLY, Keyboard::NumAstrisk);
	AddMapping(SDLK_KP_MINUS, Keyboard::NumMinus);
	AddMapping(SDLK_KP_PLUS, Keyboard::NumPlus);
	AddMapping(SDLK_KP_ENTER, Keyboard::NumEnter);
	AddMapping(SDLK_KP_1, Keyboard::Num1);
	AddMapping(SDLK_KP_2, Keyboard::Num2);
	AddMapping(SDLK_KP_3, Keyboard::Num3);
	AddMapping(SDLK_KP_4, Keyboard::Num4);
	AddMapping(SDLK_KP_5, Keyboard::Num5);
	AddMapping(SDLK_KP_6, Keyboard::Num6);
	AddMapping(SDLK_KP_7, Keyboard::Num7);
	AddMapping(SDLK_KP_8, Keyboard::Num8);
	AddMapping(SDLK_KP_9, Keyboard::Num9);
	AddMapping(SDLK_KP_0, Keyboard::Num0);
	AddMapping(SDLK_KP_PERIOD, Keyboard::NumDot);

	// Misc?
	//AddMapping(SDLK_APPLICATION,
	//AddMapping(SDLK_POWER,

	// Numpad 2
	AddMapping(SDLK_KP_EQUALS, Keyboard::NumEquals);

	// Function Keys 2
	AddMapping(SDLK_F13, Keyboard::F13);
	AddMapping(SDLK_F14, Keyboard::F14);
	AddMapping(SDLK_F15, Keyboard::F15);
	AddMapping(SDLK_F16, Keyboard::F16);
	AddMapping(SDLK_F17, Keyboard::F17);
	AddMapping(SDLK_F18, Keyboard::F18);
	AddMapping(SDLK_F19, Keyboard::F19);
	AddMapping(SDLK_F20, Keyboard::F20);
	AddMapping(SDLK_F21, Keyboard::F21);
	AddMapping(SDLK_F22, Keyboard::F22);
	AddMapping(SDLK_F23, Keyboard::F23);

	//AddMapping(SDLK_EXECUTE,
	//AddMapping(SDLK_HELP,

	AddMapping(SDLK_MENU, Keyboard::Menu);

	//AddMapping(SDLK_SELECT,
	//AddMapping(SDLK_STOP,
	//AddMapping(SDLK_AGAIN,
	//AddMapping(SDLK_UNDO,
	//AddMapping(SDLK_CUT,
	//AddMapping(SDLK_COPY,
	//AddMapping(SDLK_PASTE,
	//AddMapping(SDLK_FIND,

	AddMapping(SDLK_MUTE, Keyboard::VolumeMute);
	AddMapping(SDLK_VOLUMEUP, Keyboard::VolumeUp);
	AddMapping(SDLK_VOLUMEDOWN, Keyboard::VolumeDown);

	AddMapping(SDLK_KP_COMMA, Keyboard::NumComma);

	//AddMapping(SDLK_KP_EQUALSAS400
	//AddMapping(SDLK_ALTERASE

	AddMapping(SDLK_SYSREQ, Keyboard::SystemRequest);

	//AddMapping(SDLK_CANCEL
	//AddMapping(SDLK_CLEAR
	//AddMapping(SDLK_PRIOR
	//AddMapping(SDLK_RETURN2
	//AddMapping(SDLK_SEPARATOR
	//AddMapping(SDLK_OUT
	//AddMapping(SDLK_OPER
	//AddMapping(SDLK_CLEARAGAIN
	//AddMapping(SDLK_CRSEL
	//AddMapping(SDLK_EXSEL
	//AddMapping(SDLK_KP_00
	//AddMapping(SDLK_KP_000
	//AddMapping(SDLK_THOUSANDSSEPARATOR
	//AddMapping(SDLK_DECIMALSEPARATOR
	//AddMapping(SDLK_CURRENCYUNIT
	//AddMapping(SDLK_CURRENCYSUBUNIT
	//AddMapping(SDLK_KP_LEFTPAREN
	//AddMapping(SDLK_KP_...

	AddMapping(SDLK_LCTRL, Keyboard::LeftControl);
	AddMapping(SDLK_LSHIFT, Keyboard::LeftShift);
	AddMapping(SDLK_LALT, Keyboard::LeftAlt);
	AddMapping(SDLK_LGUI, Keyboard::LeftOs);
	AddMapping(SDLK_RCTRL, Keyboard::RightControl);
	AddMapping(SDLK_RSHIFT, Keyboard::RightShift);
	AddMapping(SDLK_RALT, Keyboard::RightAlt);
	AddMapping(SDLK_RGUI, Keyboard::RightOs);

	//AddMapping(SDLK_MODE...

	//AddMapping(SDLK_MEDIA_PLAY, Keyboard::MediaPlay);
	//AddMapping(SDLK_MEDIA_PAUSE, Keyboard::MediaPause);
	//AddMapping(SDLK_MEDIA_RECORD...
	//AddMapping(SDLK_MEDIA_NEXT_TRACK, Keyboard::MediaNext);
	//AddMapping(SDLK_MEDIA_PREVIOUS_TRACK, Keyboard::MediaPrevious);
	//AddMapping(SDLK_MEDIA_STOP...

	// TODO: ...
}
