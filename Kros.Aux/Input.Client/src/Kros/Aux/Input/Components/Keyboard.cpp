#include "Keyboard.hpp"

#include <boost/uuid/nil_generator.hpp>

#include "Unicorn/Aux/Input/Session.hpp"

using namespace std;
using namespace boost::uuids;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Aux::Input;

namespace
{
	Component<void> ExportKeyComponent(utf8 name, HidUsage hidUsage, optional<OIS::KeyCode> oisKeyCode)
	{
		ComponentInfo info;
		info.Name = name;
		info.EngUsaHidUsage = hidUsage;
		info.OisKeyCode = oisKeyCode;

		return
			Session::GetInstance().ExportComponent<void>
			(
				Id(nil_uuid(), "0.Unicorn.Aux.Input." + name),
				move(info)
			);
	}
}

namespace Unicorn::Aux::Input::Components
{
	// English Alphabetical
	Component Keyboard::A = ExportKeyComponent("A", { HidUsagePage::KeyboardKeypad, 0x04 }, OIS::KC_A);
	Component Keyboard::B = ExportKeyComponent("B", { HidUsagePage::KeyboardKeypad, 0x05 }, OIS::KC_B);
	Component Keyboard::C = ExportKeyComponent("C", { HidUsagePage::KeyboardKeypad, 0x06 }, OIS::KC_C);
	Component Keyboard::D = ExportKeyComponent("D", { HidUsagePage::KeyboardKeypad, 0x07 }, OIS::KC_D);
	Component Keyboard::E = ExportKeyComponent("E", { HidUsagePage::KeyboardKeypad, 0x08 }, OIS::KC_E);
	Component Keyboard::F = ExportKeyComponent("F", { HidUsagePage::KeyboardKeypad, 0x09 }, OIS::KC_F);
	Component Keyboard::G = ExportKeyComponent("G", { HidUsagePage::KeyboardKeypad, 0x0A }, OIS::KC_G);
	Component Keyboard::H = ExportKeyComponent("H", { HidUsagePage::KeyboardKeypad, 0x0B }, OIS::KC_H);
	Component Keyboard::I = ExportKeyComponent("I", { HidUsagePage::KeyboardKeypad, 0x0C }, OIS::KC_I);
	Component Keyboard::J = ExportKeyComponent("J", { HidUsagePage::KeyboardKeypad, 0x0D }, OIS::KC_J);
	Component Keyboard::K = ExportKeyComponent("K", { HidUsagePage::KeyboardKeypad, 0x0E }, OIS::KC_K);
	Component Keyboard::L = ExportKeyComponent("L", { HidUsagePage::KeyboardKeypad, 0x0F }, OIS::KC_L);
	Component Keyboard::M = ExportKeyComponent("M", { HidUsagePage::KeyboardKeypad, 0x10 }, OIS::KC_M);
	Component Keyboard::N = ExportKeyComponent("N", { HidUsagePage::KeyboardKeypad, 0x11 }, OIS::KC_N);
	Component Keyboard::O = ExportKeyComponent("O", { HidUsagePage::KeyboardKeypad, 0x12 }, OIS::KC_O);
	Component Keyboard::P = ExportKeyComponent("P", { HidUsagePage::KeyboardKeypad, 0x13 }, OIS::KC_P);
	Component Keyboard::Q = ExportKeyComponent("Q", { HidUsagePage::KeyboardKeypad, 0x14 }, OIS::KC_Q);
	Component Keyboard::R = ExportKeyComponent("R", { HidUsagePage::KeyboardKeypad, 0x15 }, OIS::KC_R);
	Component Keyboard::S = ExportKeyComponent("S", { HidUsagePage::KeyboardKeypad, 0x16 }, OIS::KC_S);
	Component Keyboard::T = ExportKeyComponent("T", { HidUsagePage::KeyboardKeypad, 0x17 }, OIS::KC_T);
	Component Keyboard::U = ExportKeyComponent("U", { HidUsagePage::KeyboardKeypad, 0x18 }, OIS::KC_U);
	Component Keyboard::V = ExportKeyComponent("V", { HidUsagePage::KeyboardKeypad, 0x19 }, OIS::KC_V);
	Component Keyboard::W = ExportKeyComponent("W", { HidUsagePage::KeyboardKeypad, 0x1A }, OIS::KC_W);
	Component Keyboard::X = ExportKeyComponent("X", { HidUsagePage::KeyboardKeypad, 0x1B }, OIS::KC_X);
	Component Keyboard::Y = ExportKeyComponent("Y", { HidUsagePage::KeyboardKeypad, 0x1C }, OIS::KC_Y);
	Component Keyboard::Z = ExportKeyComponent("Z", { HidUsagePage::KeyboardKeypad, 0x1D }, OIS::KC_Z);

	// Decimal Digits
	Component Keyboard::_1 = ExportKeyComponent("1", { HidUsagePage::KeyboardKeypad, 0x1E }, OIS::KC_1);
	Component Keyboard::_2 = ExportKeyComponent("2", { HidUsagePage::KeyboardKeypad, 0x1F }, OIS::KC_2);
	Component Keyboard::_3 = ExportKeyComponent("3", { HidUsagePage::KeyboardKeypad, 0x20 }, OIS::KC_3);
	Component Keyboard::_4 = ExportKeyComponent("4", { HidUsagePage::KeyboardKeypad, 0x21 }, OIS::KC_4);
	Component Keyboard::_5 = ExportKeyComponent("5", { HidUsagePage::KeyboardKeypad, 0x22 }, OIS::KC_5);
	Component Keyboard::_6 = ExportKeyComponent("6", { HidUsagePage::KeyboardKeypad, 0x23 }, OIS::KC_6);
	Component Keyboard::_7 = ExportKeyComponent("7", { HidUsagePage::KeyboardKeypad, 0x24 }, OIS::KC_7);
	Component Keyboard::_8 = ExportKeyComponent("8", { HidUsagePage::KeyboardKeypad, 0x25 }, OIS::KC_8);
	Component Keyboard::_9 = ExportKeyComponent("9", { HidUsagePage::KeyboardKeypad, 0x26 }, OIS::KC_9);
	Component Keyboard::_0 = ExportKeyComponent("0", { HidUsagePage::KeyboardKeypad, 0x27 }, OIS::KC_0);

	// Control 0
	Component Keyboard::Enter		= ExportKeyComponent("Enter",		{ HidUsagePage::KeyboardKeypad, 0x28 }, OIS::KC_RETURN);
	Component Keyboard::Escape		= ExportKeyComponent("Escape",		{ HidUsagePage::KeyboardKeypad, 0x29 }, OIS::KC_ESCAPE);
	Component Keyboard::Backspace	= ExportKeyComponent("Backspace",	{ HidUsagePage::KeyboardKeypad, 0x2A }, OIS::KC_BACK);
	Component Keyboard::Tab			= ExportKeyComponent("Tab",			{ HidUsagePage::KeyboardKeypad, 0x2B }, OIS::KC_TAB);

	// Misc Symbols
	Component Keyboard::Space			= ExportKeyComponent("Space",	{ HidUsagePage::KeyboardKeypad, 0x2C }, OIS::KC_SPACE);
	Component Keyboard::Minus			= ExportKeyComponent("-",		{ HidUsagePage::KeyboardKeypad, 0x2D }, OIS::KC_MINUS);
	Component Keyboard::Equals			= ExportKeyComponent("=",		{ HidUsagePage::KeyboardKeypad, 0x2E }, OIS::KC_EQUALS);
	Component Keyboard::LeftBracket		= ExportKeyComponent("[",		{ HidUsagePage::KeyboardKeypad, 0x2F }, OIS::KC_LBRACKET);
	Component Keyboard::RightBracket	= ExportKeyComponent("]",		{ HidUsagePage::KeyboardKeypad, 0x30 }, OIS::KC_RBRACKET);
	Component Keyboard::Backslash		= ExportKeyComponent("\\",		{ HidUsagePage::KeyboardKeypad, 0x31 }, OIS::KC_BACKSLASH);
	Component Keyboard::NumberSign		= ExportKeyComponent("#",		{ HidUsagePage::KeyboardKeypad, 0x32 }, nullopt /* Non-US */);
	Component Keyboard::Semicolon		= ExportKeyComponent(";",		{ HidUsagePage::KeyboardKeypad, 0x33 }, OIS::KC_SEMICOLON);
	Component Keyboard::Apostrophe		= ExportKeyComponent("'",		{ HidUsagePage::KeyboardKeypad, 0x34 }, OIS::KC_APOSTROPHE);
	Component Keyboard::GraveAccent		= ExportKeyComponent("`",		{ HidUsagePage::KeyboardKeypad, 0x35 }, OIS::KC_GRAVE);
	Component Keyboard::Comma			= ExportKeyComponent(",",		{ HidUsagePage::KeyboardKeypad, 0x36 }, OIS::KC_COMMA);
	Component Keyboard::Period			= ExportKeyComponent(".",		{ HidUsagePage::KeyboardKeypad, 0x37 }, OIS::KC_PERIOD);
	Component Keyboard::ForwardSlash	= ExportKeyComponent("/",		{ HidUsagePage::KeyboardKeypad, 0x38 }, OIS::KC_SLASH);

	// Control 1 and Function Keys 0
	Component Keyboard::CapsLock	= ExportKeyComponent("Caps Lock",	{ HidUsagePage::KeyboardKeypad, 0x39 }, OIS::KC_CAPITAL);
	Component Keyboard::F1			= ExportKeyComponent("F1",			{ HidUsagePage::KeyboardKeypad, 0x3A }, OIS::KC_F1);
	Component Keyboard::F2			= ExportKeyComponent("F2",			{ HidUsagePage::KeyboardKeypad, 0x3B }, OIS::KC_F2);
	Component Keyboard::F3			= ExportKeyComponent("F3",			{ HidUsagePage::KeyboardKeypad, 0x3C }, OIS::KC_F3);
	Component Keyboard::F4			= ExportKeyComponent("F4",			{ HidUsagePage::KeyboardKeypad, 0x3D }, OIS::KC_F4);
	Component Keyboard::F5			= ExportKeyComponent("F5",			{ HidUsagePage::KeyboardKeypad, 0x3E }, OIS::KC_F5);
	Component Keyboard::F6			= ExportKeyComponent("F6",			{ HidUsagePage::KeyboardKeypad, 0x3F }, OIS::KC_F6);
	Component Keyboard::F7			= ExportKeyComponent("F7",			{ HidUsagePage::KeyboardKeypad, 0x40 }, OIS::KC_F7);
	Component Keyboard::F8			= ExportKeyComponent("F8",			{ HidUsagePage::KeyboardKeypad, 0x41 }, OIS::KC_F8);
	Component Keyboard::F9			= ExportKeyComponent("F9",			{ HidUsagePage::KeyboardKeypad, 0x42 }, OIS::KC_F9);
	Component Keyboard::F10			= ExportKeyComponent("F10",			{ HidUsagePage::KeyboardKeypad, 0x43 }, OIS::KC_F10);
	Component Keyboard::F11			= ExportKeyComponent("F11",			{ HidUsagePage::KeyboardKeypad, 0x44 }, OIS::KC_F11);
	Component Keyboard::F12			= ExportKeyComponent("F12",			{ HidUsagePage::KeyboardKeypad, 0x45 }, OIS::KC_F12);

	// Note: Not the same as System Request, despite OIS classification.
	Component Keyboard::PrintScreen	= ExportKeyComponent("Print Screen",	{ HidUsagePage::KeyboardKeypad, 0x46 }, OIS::KC_SYSRQ);
	Component Keyboard::ScrollLock	= ExportKeyComponent("Scroll Lock",		{ HidUsagePage::KeyboardKeypad, 0x47 }, OIS::KC_SCROLL);
	Component Keyboard::PauseBreak	= ExportKeyComponent("Pause/Break",		{ HidUsagePage::KeyboardKeypad, 0x48 }, OIS::KC_PAUSE);

	// Text Manipulation and Navigation Keys
	Component Keyboard::Insert		= ExportKeyComponent("Insert",		{ HidUsagePage::KeyboardKeypad, 0x49 }, OIS::KC_INSERT);
	Component Keyboard::Home		= ExportKeyComponent("Home",		{ HidUsagePage::KeyboardKeypad, 0x4A }, OIS::KC_HOME);
	Component Keyboard::PageUp		= ExportKeyComponent("Page Up",		{ HidUsagePage::KeyboardKeypad, 0x4B }, OIS::KC_PGUP);
	Component Keyboard::Delete		= ExportKeyComponent("Delete",		{ HidUsagePage::KeyboardKeypad, 0x4C }, OIS::KC_DELETE);
	Component Keyboard::End			= ExportKeyComponent("End",			{ HidUsagePage::KeyboardKeypad, 0x4D }, OIS::KC_END);
	Component Keyboard::PageDown	= ExportKeyComponent("Page Down",	{ HidUsagePage::KeyboardKeypad, 0x4E }, OIS::KC_PGDOWN);

	// Arrow Keys
	Component Keyboard::ArrowRight	= ExportKeyComponent("\u2192",	{ HidUsagePage::KeyboardKeypad, 0x4F }, OIS::KC_RIGHT);
	Component Keyboard::ArrowLeft	= ExportKeyComponent("\u2190",	{ HidUsagePage::KeyboardKeypad, 0x50 }, OIS::KC_LEFT);
	Component Keyboard::ArrowDown	= ExportKeyComponent("\u2193",	{ HidUsagePage::KeyboardKeypad, 0x51 }, OIS::KC_DOWN);
	Component Keyboard::ArrowUp		= ExportKeyComponent("\u2191",	{ HidUsagePage::KeyboardKeypad, 0x52 }, OIS::KC_UP);

	// Number Keypad 0
	Component Keyboard::NumLock			= ExportKeyComponent("Num Lock",	{ HidUsagePage::KeyboardKeypad, 0x53 }, OIS::KC_NUMLOCK);
	Component Keyboard::NumForwardSlash	= ExportKeyComponent("Num /",		{ HidUsagePage::KeyboardKeypad, 0x54 }, OIS::KC_DIVIDE);
	Component Keyboard::NumAstrisk		= ExportKeyComponent("Num *",		{ HidUsagePage::KeyboardKeypad, 0x55 }, OIS::KC_MULTIPLY);
	Component Keyboard::NumMinus		= ExportKeyComponent("Num -",		{ HidUsagePage::KeyboardKeypad, 0x56 }, OIS::KC_SUBTRACT);
	Component Keyboard::NumPlus			= ExportKeyComponent("Num +",		{ HidUsagePage::KeyboardKeypad, 0x57 }, OIS::KC_ADD);
	Component Keyboard::NumEnter		= ExportKeyComponent("Num Enter",	{ HidUsagePage::KeyboardKeypad, 0x58 }, OIS::KC_NUMPADENTER);
	Component Keyboard::Num1			= ExportKeyComponent("Num 1",		{ HidUsagePage::KeyboardKeypad, 0x59 }, OIS::KC_NUMPAD1);
	Component Keyboard::Num2			= ExportKeyComponent("Num 2",		{ HidUsagePage::KeyboardKeypad, 0x5A }, OIS::KC_NUMPAD2);
	Component Keyboard::Num3			= ExportKeyComponent("Num 3",		{ HidUsagePage::KeyboardKeypad, 0x5B }, OIS::KC_NUMPAD3);
	Component Keyboard::Num4			= ExportKeyComponent("Num 4",		{ HidUsagePage::KeyboardKeypad, 0x5C }, OIS::KC_NUMPAD4);
	Component Keyboard::Num5			= ExportKeyComponent("Num 5",		{ HidUsagePage::KeyboardKeypad, 0x5D }, OIS::KC_NUMPAD5);
	Component Keyboard::Num6			= ExportKeyComponent("Num 6",		{ HidUsagePage::KeyboardKeypad, 0x5E }, OIS::KC_NUMPAD6);
	Component Keyboard::Num7			= ExportKeyComponent("Num 7",		{ HidUsagePage::KeyboardKeypad, 0x5F }, OIS::KC_NUMPAD7);
	Component Keyboard::Num8			= ExportKeyComponent("Num 8",		{ HidUsagePage::KeyboardKeypad, 0x60 }, OIS::KC_NUMPAD8);
	Component Keyboard::Num9			= ExportKeyComponent("Num 9",		{ HidUsagePage::KeyboardKeypad, 0x61 }, OIS::KC_NUMPAD9);
	Component Keyboard::Num0			= ExportKeyComponent("Num 0",		{ HidUsagePage::KeyboardKeypad, 0x62 }, OIS::KC_NUMPAD0);
	Component Keyboard::NumDot			= ExportKeyComponent("Num .",		{ HidUsagePage::KeyboardKeypad, 0x63 }, OIS::KC_DECIMAL);

	// Note: Already exists.
	//Component Keyboard::Backslash		= ExportKeyComponent("\\",		{ HidUsagePage::KeyboardKeypad, 0x64 }, nullopt /* Non-US */);

	Component Keyboard::Menu			= ExportKeyComponent("Menu",	{ HidUsagePage::KeyboardKeypad, 0x65 }, OIS::KC_APPS);
	// Note: HID Keyboard Usage ID 0x66 is not a real key.

	Component Keyboard::NumEquals		= ExportKeyComponent("Num =",	{ HidUsagePage::KeyboardKeypad, 0x67 }, OIS::KC_NUMPADEQUALS);

	// Functions Keys 1
	Component Keyboard::F13	= ExportKeyComponent("F13",	{ HidUsagePage::KeyboardKeypad, 0x68 }, OIS::KC_F13);
	Component Keyboard::F14	= ExportKeyComponent("F14",	{ HidUsagePage::KeyboardKeypad, 0x69 }, OIS::KC_F14);
	Component Keyboard::F15	= ExportKeyComponent("F15",	{ HidUsagePage::KeyboardKeypad, 0x6A }, OIS::KC_F15);
	Component Keyboard::F16	= ExportKeyComponent("F16",	{ HidUsagePage::KeyboardKeypad, 0x6B }, nullopt);
	Component Keyboard::F17	= ExportKeyComponent("F17",	{ HidUsagePage::KeyboardKeypad, 0x6C }, nullopt);
	Component Keyboard::F18	= ExportKeyComponent("F18",	{ HidUsagePage::KeyboardKeypad, 0x6D }, nullopt);
	Component Keyboard::F19	= ExportKeyComponent("F19",	{ HidUsagePage::KeyboardKeypad, 0x6E }, nullopt);
	Component Keyboard::F20	= ExportKeyComponent("F20",	{ HidUsagePage::KeyboardKeypad, 0x6F }, nullopt);
	Component Keyboard::F21	= ExportKeyComponent("F21",	{ HidUsagePage::KeyboardKeypad, 0x70 }, nullopt);
	Component Keyboard::F22	= ExportKeyComponent("F22",	{ HidUsagePage::KeyboardKeypad, 0x71 }, nullopt);
	Component Keyboard::F23	= ExportKeyComponent("F23",	{ HidUsagePage::KeyboardKeypad, 0x72 }, nullopt);
	Component Keyboard::F24	= ExportKeyComponent("F24",	{ HidUsagePage::KeyboardKeypad, 0x73 }, nullopt);

	// TODO: From HID: Execute, Help, Menu, Select
	// TODO: From HID: Stop, Again
	// TODO: From HID: Undo, Cut, Copy, Paste, Find

	// Volume Keys
	Component Keyboard::VolumeMute	= ExportKeyComponent("Volume Mute",	{ HidUsagePage::KeyboardKeypad, 0x7F }, OIS::KC_MUTE);
	Component Keyboard::VolumeUp	= ExportKeyComponent("Volume Up",	{ HidUsagePage::KeyboardKeypad, 0x80 }, OIS::KC_VOLUMEUP);
	Component Keyboard::VolumeDown	= ExportKeyComponent("Volume Down",	{ HidUsagePage::KeyboardKeypad, 0x81 }, OIS::KC_VOLUMEDOWN);

	// Note: HID Keyboard Usage ID 0x82 Redundant Locking Version of Caps Lock Key
	// Note: HID Keyboard Usage ID 0x83 Redundant Locking Version of Num Lock Key
	// Note: HID Keyboard Usage ID 0x84 Redundant Locking Version of Scroll Lock Key

	// Number Keypad 1
	Component Keyboard::NumComma	= ExportKeyComponent("Num ,",	{ HidUsagePage::KeyboardKeypad, 0x85 }, OIS::KC_NUMPADCOMMA);
	// Note: HID Keyboard Usage ID 0x86 seems to be a Redundant Version of Keypad =

	// TODO: From HID: International Keys
	// TODO: From HID: International2 / Katakana/Hiragana / Kana
	// TODO: From HID: International4 / Henkan (Japanese Conversion) / ?XFER
	// TODO: From HID: International5 / Muhenkan (Japanese Non-Conversion) / ?NFER

	// Hangul/한글 (Korean script)
	Component Keyboard::Hangul			= ExportKeyComponent("Hangul",			{ HidUsagePage::KeyboardKeypad, 0x90 },  nullopt);
	// Hanja/漢字 (Korean script)
	Component Keyboard::Hanja			= ExportKeyComponent("Hanja",			{ HidUsagePage::KeyboardKeypad, 0x91 },  nullopt);

	// TODO: OIS Values for Japanese Input Keys
	// Katakana/カタカナ (Japanese script)
	Component Keyboard::Katakana		= ExportKeyComponent("Katakana",		{ HidUsagePage::KeyboardKeypad, 0x92 },  nullopt);
	// Hiragana/ひらがな (Japanese script)
	Component Keyboard::Hiragana		= ExportKeyComponent("Hiragana",		{ HidUsagePage::KeyboardKeypad, 0x93 },  nullopt);
	// Zenkaku/Hankaku (Japanese full-width/half-width)
	Component Keyboard::ZenkakuHankaku	= ExportKeyComponent("Zenkaku/Hankaku",	{ HidUsagePage::KeyboardKeypad, 0x94 },  nullopt);

	// TODO: From HID: Remaining LANG Keys

	// TODO: From HID: Alernative Erase

	Component Keyboard::SystemRequest	= ExportKeyComponent("System Request", { HidUsagePage::KeyboardKeypad, 0x9A }, nullopt);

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
	Component Keyboard::LeftControl		= ExportKeyComponent("Left Control",	{ HidUsagePage::KeyboardKeypad, 0xE0 }, OIS::KC_LCONTROL);
	Component Keyboard::LeftShift		= ExportKeyComponent("Left Shift",		{ HidUsagePage::KeyboardKeypad, 0xE1 }, OIS::KC_LSHIFT);
	Component Keyboard::LeftAlt			= ExportKeyComponent("Left Alt",		{ HidUsagePage::KeyboardKeypad, 0xE2 }, OIS::KC_LMENU);
	Component Keyboard::LeftOs			= ExportKeyComponent("Left OS",			{ HidUsagePage::KeyboardKeypad, 0xE3 }, OIS::KC_LWIN);
	Component Keyboard::RightControl	= ExportKeyComponent("Right Control",	{ HidUsagePage::KeyboardKeypad, 0xE4 }, OIS::KC_RCONTROL);
	Component Keyboard::RightShift		= ExportKeyComponent("Right Shift",		{ HidUsagePage::KeyboardKeypad, 0xE5 }, OIS::KC_RSHIFT);
	Component Keyboard::RightAlt		= ExportKeyComponent("Right Alt",		{ HidUsagePage::KeyboardKeypad, 0xE6 }, OIS::KC_RMENU);
	Component Keyboard::RightOs			= ExportKeyComponent("Right OS",		{ HidUsagePage::KeyboardKeypad, 0xE7 }, OIS::KC_RWIN);

	// TODO: Component Keyboard::MediaNext		= ExportKeyComponent("Media Next",			{ HidUsagePage::Consumer, 0x0B5 }, OIS::KC_NEXTTRACK);
	// TODO: Component Keyboard::MediaPrevious	= ExportKeyComponent("Media Previous",		{ HidUsagePage::Consumer, 0x0B6 }, OIS::KC_PREVTRACK);
	// TODO: Component Keyboard::MediaPlayPause	= ExportKeyComponent("Media Play/Pause",	{ HidUsagePage::Consumer, 0x0CD }, OIS::KC_PLAYPAUSE);
	// TODO: Component Keyboard::Calculator		= ExportKeyComponent("Calculator",			{ HidUsagePage::Consumer, 0x192 }, OIS::KC_CALCULATOR);
}
