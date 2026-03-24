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

#include "Keyboard.hpp"

#include <boost/uuid/nil_generator.hpp>

#include "Kros/Aux/Input/Session.hpp"

using namespace std;
using namespace boost::uuids;
using namespace Kros::Utils;
using namespace Kros::Utils::Text;
using namespace Kros::Core;
using namespace Kros::Aux::Input;

namespace
{
	Component<void> ExportKeyComponent(utf8 name, HidUsage hidUsage)
	{
		ComponentInfo info;
		info.Name = name;
		info.EngUsaHidUsage = hidUsage;

		return
			Session::GetInstance().ExportComponent<void>
			(
				Id(nil_uuid(), "0.Kros.Aux.Input." + name),
				move(info)
			);
	}
}

namespace Kros::Aux::Input::Components
{
	// English Alphabetical
	Component Keyboard::A = ExportKeyComponent("A", { HidUsagePage::KeyboardKeypad, 0x04 });
	Component Keyboard::B = ExportKeyComponent("B", { HidUsagePage::KeyboardKeypad, 0x05 });
	Component Keyboard::C = ExportKeyComponent("C", { HidUsagePage::KeyboardKeypad, 0x06 });
	Component Keyboard::D = ExportKeyComponent("D", { HidUsagePage::KeyboardKeypad, 0x07 });
	Component Keyboard::E = ExportKeyComponent("E", { HidUsagePage::KeyboardKeypad, 0x08 });
	Component Keyboard::F = ExportKeyComponent("F", { HidUsagePage::KeyboardKeypad, 0x09 });
	Component Keyboard::G = ExportKeyComponent("G", { HidUsagePage::KeyboardKeypad, 0x0A });
	Component Keyboard::H = ExportKeyComponent("H", { HidUsagePage::KeyboardKeypad, 0x0B });
	Component Keyboard::I = ExportKeyComponent("I", { HidUsagePage::KeyboardKeypad, 0x0C });
	Component Keyboard::J = ExportKeyComponent("J", { HidUsagePage::KeyboardKeypad, 0x0D });
	Component Keyboard::K = ExportKeyComponent("K", { HidUsagePage::KeyboardKeypad, 0x0E });
	Component Keyboard::L = ExportKeyComponent("L", { HidUsagePage::KeyboardKeypad, 0x0F });
	Component Keyboard::M = ExportKeyComponent("M", { HidUsagePage::KeyboardKeypad, 0x10 });
	Component Keyboard::N = ExportKeyComponent("N", { HidUsagePage::KeyboardKeypad, 0x11 });
	Component Keyboard::O = ExportKeyComponent("O", { HidUsagePage::KeyboardKeypad, 0x12 });
	Component Keyboard::P = ExportKeyComponent("P", { HidUsagePage::KeyboardKeypad, 0x13 });
	Component Keyboard::Q = ExportKeyComponent("Q", { HidUsagePage::KeyboardKeypad, 0x14 });
	Component Keyboard::R = ExportKeyComponent("R", { HidUsagePage::KeyboardKeypad, 0x15 });
	Component Keyboard::S = ExportKeyComponent("S", { HidUsagePage::KeyboardKeypad, 0x16 });
	Component Keyboard::T = ExportKeyComponent("T", { HidUsagePage::KeyboardKeypad, 0x17 });
	Component Keyboard::U = ExportKeyComponent("U", { HidUsagePage::KeyboardKeypad, 0x18 });
	Component Keyboard::V = ExportKeyComponent("V", { HidUsagePage::KeyboardKeypad, 0x19 });
	Component Keyboard::W = ExportKeyComponent("W", { HidUsagePage::KeyboardKeypad, 0x1A });
	Component Keyboard::X = ExportKeyComponent("X", { HidUsagePage::KeyboardKeypad, 0x1B });
	Component Keyboard::Y = ExportKeyComponent("Y", { HidUsagePage::KeyboardKeypad, 0x1C });
	Component Keyboard::Z = ExportKeyComponent("Z", { HidUsagePage::KeyboardKeypad, 0x1D });

	// Decimal Digits
	Component Keyboard::_1 = ExportKeyComponent("1", { HidUsagePage::KeyboardKeypad, 0x1E });
	Component Keyboard::_2 = ExportKeyComponent("2", { HidUsagePage::KeyboardKeypad, 0x1F });
	Component Keyboard::_3 = ExportKeyComponent("3", { HidUsagePage::KeyboardKeypad, 0x20 });
	Component Keyboard::_4 = ExportKeyComponent("4", { HidUsagePage::KeyboardKeypad, 0x21 });
	Component Keyboard::_5 = ExportKeyComponent("5", { HidUsagePage::KeyboardKeypad, 0x22 });
	Component Keyboard::_6 = ExportKeyComponent("6", { HidUsagePage::KeyboardKeypad, 0x23 });
	Component Keyboard::_7 = ExportKeyComponent("7", { HidUsagePage::KeyboardKeypad, 0x24 });
	Component Keyboard::_8 = ExportKeyComponent("8", { HidUsagePage::KeyboardKeypad, 0x25 });
	Component Keyboard::_9 = ExportKeyComponent("9", { HidUsagePage::KeyboardKeypad, 0x26 });
	Component Keyboard::_0 = ExportKeyComponent("0", { HidUsagePage::KeyboardKeypad, 0x27 });

	// Control 0
	Component Keyboard::Enter		= ExportKeyComponent("Enter",		{ HidUsagePage::KeyboardKeypad, 0x28 });
	Component Keyboard::Escape		= ExportKeyComponent("Escape",		{ HidUsagePage::KeyboardKeypad, 0x29 });
	Component Keyboard::Backspace	= ExportKeyComponent("Backspace",	{ HidUsagePage::KeyboardKeypad, 0x2A });
	Component Keyboard::Tab			= ExportKeyComponent("Tab",			{ HidUsagePage::KeyboardKeypad, 0x2B });

	// Misc Symbols
	Component Keyboard::Space			= ExportKeyComponent("Space",	{ HidUsagePage::KeyboardKeypad, 0x2C });
	Component Keyboard::Minus			= ExportKeyComponent("-",		{ HidUsagePage::KeyboardKeypad, 0x2D });
	Component Keyboard::Equals			= ExportKeyComponent("=",		{ HidUsagePage::KeyboardKeypad, 0x2E });
	Component Keyboard::LeftBracket		= ExportKeyComponent("[",		{ HidUsagePage::KeyboardKeypad, 0x2F });
	Component Keyboard::RightBracket	= ExportKeyComponent("]",		{ HidUsagePage::KeyboardKeypad, 0x30 });
	Component Keyboard::Backslash		= ExportKeyComponent("\\",		{ HidUsagePage::KeyboardKeypad, 0x31 });
	Component Keyboard::NumberSign		= ExportKeyComponent("#",		{ HidUsagePage::KeyboardKeypad, 0x32 });
	Component Keyboard::Semicolon		= ExportKeyComponent(";",		{ HidUsagePage::KeyboardKeypad, 0x33 });
	Component Keyboard::Apostrophe		= ExportKeyComponent("'",		{ HidUsagePage::KeyboardKeypad, 0x34 });
	Component Keyboard::GraveAccent		= ExportKeyComponent("`",		{ HidUsagePage::KeyboardKeypad, 0x35 });
	Component Keyboard::Comma			= ExportKeyComponent(",",		{ HidUsagePage::KeyboardKeypad, 0x36 });
	Component Keyboard::Period			= ExportKeyComponent(".",		{ HidUsagePage::KeyboardKeypad, 0x37 });
	Component Keyboard::ForwardSlash	= ExportKeyComponent("/",		{ HidUsagePage::KeyboardKeypad, 0x38 });

	// Control 1 and Function Keys 0
	Component Keyboard::CapsLock	= ExportKeyComponent("Caps Lock",	{ HidUsagePage::KeyboardKeypad, 0x39 });
	Component Keyboard::F1			= ExportKeyComponent("F1",			{ HidUsagePage::KeyboardKeypad, 0x3A });
	Component Keyboard::F2			= ExportKeyComponent("F2",			{ HidUsagePage::KeyboardKeypad, 0x3B });
	Component Keyboard::F3			= ExportKeyComponent("F3",			{ HidUsagePage::KeyboardKeypad, 0x3C });
	Component Keyboard::F4			= ExportKeyComponent("F4",			{ HidUsagePage::KeyboardKeypad, 0x3D });
	Component Keyboard::F5			= ExportKeyComponent("F5",			{ HidUsagePage::KeyboardKeypad, 0x3E });
	Component Keyboard::F6			= ExportKeyComponent("F6",			{ HidUsagePage::KeyboardKeypad, 0x3F });
	Component Keyboard::F7			= ExportKeyComponent("F7",			{ HidUsagePage::KeyboardKeypad, 0x40 });
	Component Keyboard::F8			= ExportKeyComponent("F8",			{ HidUsagePage::KeyboardKeypad, 0x41 });
	Component Keyboard::F9			= ExportKeyComponent("F9",			{ HidUsagePage::KeyboardKeypad, 0x42 });
	Component Keyboard::F10			= ExportKeyComponent("F10",			{ HidUsagePage::KeyboardKeypad, 0x43 });
	Component Keyboard::F11			= ExportKeyComponent("F11",			{ HidUsagePage::KeyboardKeypad, 0x44 });
	Component Keyboard::F12			= ExportKeyComponent("F12",			{ HidUsagePage::KeyboardKeypad, 0x45 });

	Component Keyboard::PrintScreen	= ExportKeyComponent("Print Screen",	{ HidUsagePage::KeyboardKeypad, 0x46 });
	Component Keyboard::ScrollLock	= ExportKeyComponent("Scroll Lock",		{ HidUsagePage::KeyboardKeypad, 0x47 });
	Component Keyboard::PauseBreak	= ExportKeyComponent("Pause/Break",		{ HidUsagePage::KeyboardKeypad, 0x48 });

	// Text Manipulation and Navigation Keys
	Component Keyboard::Insert		= ExportKeyComponent("Insert",		{ HidUsagePage::KeyboardKeypad, 0x49 });
	Component Keyboard::Home		= ExportKeyComponent("Home",		{ HidUsagePage::KeyboardKeypad, 0x4A });
	Component Keyboard::PageUp		= ExportKeyComponent("Page Up",		{ HidUsagePage::KeyboardKeypad, 0x4B });
	Component Keyboard::Delete		= ExportKeyComponent("Delete",		{ HidUsagePage::KeyboardKeypad, 0x4C });
	Component Keyboard::End			= ExportKeyComponent("End",			{ HidUsagePage::KeyboardKeypad, 0x4D });
	Component Keyboard::PageDown	= ExportKeyComponent("Page Down",	{ HidUsagePage::KeyboardKeypad, 0x4E });

	// Arrow Keys
	Component Keyboard::ArrowRight	= ExportKeyComponent("\u2192",	{ HidUsagePage::KeyboardKeypad, 0x4F });
	Component Keyboard::ArrowLeft	= ExportKeyComponent("\u2190",	{ HidUsagePage::KeyboardKeypad, 0x50 });
	Component Keyboard::ArrowDown	= ExportKeyComponent("\u2193",	{ HidUsagePage::KeyboardKeypad, 0x51 });
	Component Keyboard::ArrowUp		= ExportKeyComponent("\u2191",	{ HidUsagePage::KeyboardKeypad, 0x52 });

	// Number Keypad 0
	Component Keyboard::NumLock			= ExportKeyComponent("Num Lock",	{ HidUsagePage::KeyboardKeypad, 0x53 });
	Component Keyboard::NumForwardSlash	= ExportKeyComponent("Num /",		{ HidUsagePage::KeyboardKeypad, 0x54 });
	Component Keyboard::NumAstrisk		= ExportKeyComponent("Num *",		{ HidUsagePage::KeyboardKeypad, 0x55 });
	Component Keyboard::NumMinus		= ExportKeyComponent("Num -",		{ HidUsagePage::KeyboardKeypad, 0x56 });
	Component Keyboard::NumPlus			= ExportKeyComponent("Num +",		{ HidUsagePage::KeyboardKeypad, 0x57 });
	Component Keyboard::NumEnter		= ExportKeyComponent("Num Enter",	{ HidUsagePage::KeyboardKeypad, 0x58 });
	Component Keyboard::Num1			= ExportKeyComponent("Num 1",		{ HidUsagePage::KeyboardKeypad, 0x59 });
	Component Keyboard::Num2			= ExportKeyComponent("Num 2",		{ HidUsagePage::KeyboardKeypad, 0x5A });
	Component Keyboard::Num3			= ExportKeyComponent("Num 3",		{ HidUsagePage::KeyboardKeypad, 0x5B });
	Component Keyboard::Num4			= ExportKeyComponent("Num 4",		{ HidUsagePage::KeyboardKeypad, 0x5C });
	Component Keyboard::Num5			= ExportKeyComponent("Num 5",		{ HidUsagePage::KeyboardKeypad, 0x5D });
	Component Keyboard::Num6			= ExportKeyComponent("Num 6",		{ HidUsagePage::KeyboardKeypad, 0x5E });
	Component Keyboard::Num7			= ExportKeyComponent("Num 7",		{ HidUsagePage::KeyboardKeypad, 0x5F });
	Component Keyboard::Num8			= ExportKeyComponent("Num 8",		{ HidUsagePage::KeyboardKeypad, 0x60 });
	Component Keyboard::Num9			= ExportKeyComponent("Num 9",		{ HidUsagePage::KeyboardKeypad, 0x61 });
	Component Keyboard::Num0			= ExportKeyComponent("Num 0",		{ HidUsagePage::KeyboardKeypad, 0x62 });
	Component Keyboard::NumDot			= ExportKeyComponent("Num .",		{ HidUsagePage::KeyboardKeypad, 0x63 });

	// Note: Already exists.
	//Component Keyboard::Backslash		= ExportKeyComponent("\\",		{ HidUsagePage::KeyboardKeypad, 0x64 });

	Component Keyboard::Menu			= ExportKeyComponent("Menu",	{ HidUsagePage::KeyboardKeypad, 0x65 });
	// Note: HID Keyboard Usage ID 0x66 is not a real key.

	Component Keyboard::NumEquals		= ExportKeyComponent("Num =",	{ HidUsagePage::KeyboardKeypad, 0x67 });

	// Functions Keys 1
	Component Keyboard::F13	= ExportKeyComponent("F13",	{ HidUsagePage::KeyboardKeypad, 0x68 });
	Component Keyboard::F14	= ExportKeyComponent("F14",	{ HidUsagePage::KeyboardKeypad, 0x69 });
	Component Keyboard::F15	= ExportKeyComponent("F15",	{ HidUsagePage::KeyboardKeypad, 0x6A });
	Component Keyboard::F16	= ExportKeyComponent("F16",	{ HidUsagePage::KeyboardKeypad, 0x6B });
	Component Keyboard::F17	= ExportKeyComponent("F17",	{ HidUsagePage::KeyboardKeypad, 0x6C });
	Component Keyboard::F18	= ExportKeyComponent("F18",	{ HidUsagePage::KeyboardKeypad, 0x6D });
	Component Keyboard::F19	= ExportKeyComponent("F19",	{ HidUsagePage::KeyboardKeypad, 0x6E });
	Component Keyboard::F20	= ExportKeyComponent("F20",	{ HidUsagePage::KeyboardKeypad, 0x6F });
	Component Keyboard::F21	= ExportKeyComponent("F21",	{ HidUsagePage::KeyboardKeypad, 0x70 });
	Component Keyboard::F22	= ExportKeyComponent("F22",	{ HidUsagePage::KeyboardKeypad, 0x71 });
	Component Keyboard::F23	= ExportKeyComponent("F23",	{ HidUsagePage::KeyboardKeypad, 0x72 });
	Component Keyboard::F24	= ExportKeyComponent("F24",	{ HidUsagePage::KeyboardKeypad, 0x73 });

	// TODO: From HID: Execute, Help, Menu, Select
	// TODO: From HID: Stop, Again
	// TODO: From HID: Undo, Cut, Copy, Paste, Find

	// Volume Keys
	Component Keyboard::VolumeMute	= ExportKeyComponent("Volume Mute",	{ HidUsagePage::KeyboardKeypad, 0x7F });
	Component Keyboard::VolumeUp	= ExportKeyComponent("Volume Up",	{ HidUsagePage::KeyboardKeypad, 0x80 });
	Component Keyboard::VolumeDown	= ExportKeyComponent("Volume Down",	{ HidUsagePage::KeyboardKeypad, 0x81 });

	// Note: HID Keyboard Usage ID 0x82 Redundant Locking Version of Caps Lock Key
	// Note: HID Keyboard Usage ID 0x83 Redundant Locking Version of Num Lock Key
	// Note: HID Keyboard Usage ID 0x84 Redundant Locking Version of Scroll Lock Key

	// Number Keypad 1
	Component Keyboard::NumComma	= ExportKeyComponent("Num ,",	{ HidUsagePage::KeyboardKeypad, 0x85 });
	// Note: HID Keyboard Usage ID 0x86 seems to be a Redundant Version of Keypad =

	// TODO: From HID: International Keys
	// TODO: From HID: International2 / Katakana/Hiragana / Kana
	// TODO: From HID: International4 / Henkan (Japanese Conversion) / ?XFER
	// TODO: From HID: International5 / Muhenkan (Japanese Non-Conversion) / ?NFER

	// Hangul/한글 (Korean script)
	Component Keyboard::Hangul			= ExportKeyComponent("Hangul",			{ HidUsagePage::KeyboardKeypad, 0x90 });
	// Hanja/漢字 (Korean script)
	Component Keyboard::Hanja			= ExportKeyComponent("Hanja",			{ HidUsagePage::KeyboardKeypad, 0x91 });

	// TODO: OIS Values for Japanese Input Keys
	// Katakana/カタカナ (Japanese script)
	Component Keyboard::Katakana		= ExportKeyComponent("Katakana",		{ HidUsagePage::KeyboardKeypad, 0x92 });
	// Hiragana/ひらがな (Japanese script)
	Component Keyboard::Hiragana		= ExportKeyComponent("Hiragana",		{ HidUsagePage::KeyboardKeypad, 0x93 });
	// Zenkaku/Hankaku (Japanese full-width/half-width)
	Component Keyboard::ZenkakuHankaku	= ExportKeyComponent("Zenkaku/Hankaku",	{ HidUsagePage::KeyboardKeypad, 0x94 });

	// TODO: From HID: Remaining LANG Keys

	// TODO: From HID: Alernative Erase

	Component Keyboard::SystemRequest	= ExportKeyComponent("System Request", { HidUsagePage::KeyboardKeypad, 0x9A });

	// TODO: From HID: Cancel, Clear, Prior, Return
	// TODO: From HID: Seperator, Out, Oper, Clear/Again, CrSel/Props, ExSel

	// Note: HID Usage IDs [0xA5-0xAF] are reserved.

	// TODO: From HID: Keypad 00, Keypad 000
	// TODO: From HID: Thousands Seperator, Decimal Seperator
	// TODO: From HID: Currency Unit
	// TODO: From HID: Currency Sub-unit
	// TODO: From HID: Keypad '(', ')', '{', '}'
	// TODO: From HID: Keypad Tab, Backspace
	// TODO: From HID: Keypad A, B, C, D, E, F
	// TODO: From HID: Keypad XOR
	// TODO: From HID: Keypad ^, %, <, >, &, &&, |, ||
	// TODO: From HID: Keypad :, #
	// TODO: From HID: Keypad Space
	// TODO: From HID: Keypad @, !
	// TODO: From HID: Keypad Memory Keys
	// TODO: From HID: Keypad +/-
	// TODO: From HID: Keypad Clear, Clear Entry
	// TODO: From HID: Keypad Binary, Octal, Decimal, Hexadecimal

	// Note: HID Usage IDs [0xDE-0xDF] are reserved.

	// Control
	Component Keyboard::LeftControl		= ExportKeyComponent("Left Control",	{ HidUsagePage::KeyboardKeypad, 0xE0 });
	Component Keyboard::LeftShift		= ExportKeyComponent("Left Shift",		{ HidUsagePage::KeyboardKeypad, 0xE1 });
	Component Keyboard::LeftAlt			= ExportKeyComponent("Left Alt",		{ HidUsagePage::KeyboardKeypad, 0xE2 });
	Component Keyboard::LeftOs			= ExportKeyComponent("Left OS",			{ HidUsagePage::KeyboardKeypad, 0xE3 });
	Component Keyboard::RightControl	= ExportKeyComponent("Right Control",	{ HidUsagePage::KeyboardKeypad, 0xE4 });
	Component Keyboard::RightShift		= ExportKeyComponent("Right Shift",		{ HidUsagePage::KeyboardKeypad, 0xE5 });
	Component Keyboard::RightAlt		= ExportKeyComponent("Right Alt",		{ HidUsagePage::KeyboardKeypad, 0xE6 });
	Component Keyboard::RightOs			= ExportKeyComponent("Right OS",		{ HidUsagePage::KeyboardKeypad, 0xE7 });

	// TODO: Component Keyboard::MediaNext		= ExportKeyComponent("Media Next",			{ HidUsagePage::Consumer, 0x0B5 });
	// TODO: Component Keyboard::MediaPrevious	= ExportKeyComponent("Media Previous",		{ HidUsagePage::Consumer, 0x0B6 });
	// TODO: Component Keyboard::MediaPlayPause	= ExportKeyComponent("Media Play/Pause",	{ HidUsagePage::Consumer, 0x0CD });
	// TODO: Component Keyboard::Calculator		= ExportKeyComponent("Calculator",			{ HidUsagePage::Consumer, 0x192 });
}
