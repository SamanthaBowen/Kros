#include "KeySymbols.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Input::detail;

namespace
{
	enum HidUsagePage :
		uint16_t
	{
		KeyboardKeypad	= 0x07,
		Consumer		= 0x0C,
	};

	struct HidUsage
	{
		HidUsagePage Page;
		uint16_t Id;
	};
}

struct Unicorn::Xr::Input::detail::KeySymbolImpl
{
	public:
		utf8 Name;
		uint8_t HidUsageId; // TODO: Rename to EnUsHidUsageId;
		OIS::KeyCode OisKeyCode;

		inline KeySymbolImpl(utf8 name, uint8_t hidUsageId, OIS::KeyCode oisKeyCode) :
			Name(move(name)),
			HidUsageId(hidUsageId),
			OisKeyCode(oisKeyCode)
		{
		}
};

utf8 KeySymbol::GetName() const
{
	return mImpl->Name;
}

uint8_t KeySymbol::GetHidUsageId() const
{
	return mImpl->HidUsageId;
}

OIS::KeyCode KeySymbol::GetOisKeyCode() const
{
	return mImpl->OisKeyCode;
}

namespace
{
	// English Alphabetical
	KeySymbolImpl gKeyA { "A", 0x04, OIS::KC_A };
	KeySymbolImpl gKeyB { "B", 0x05, OIS::KC_B };
	KeySymbolImpl gKeyC { "C", 0x06, OIS::KC_C };
	KeySymbolImpl gKeyD { "D", 0x07, OIS::KC_D };
	KeySymbolImpl gKeyE { "E", 0x08, OIS::KC_E };
	KeySymbolImpl gKeyF { "F", 0x09, OIS::KC_F };
	KeySymbolImpl gKeyG { "G", 0x0A, OIS::KC_G };
	KeySymbolImpl gKeyH { "H", 0x0B, OIS::KC_H };
	KeySymbolImpl gKeyI { "I", 0x0C, OIS::KC_I };
	KeySymbolImpl gKeyJ { "J", 0x0D, OIS::KC_J };
	KeySymbolImpl gKeyK { "K", 0x0E, OIS::KC_K };
	KeySymbolImpl gKeyL { "L", 0x0F, OIS::KC_L };
	KeySymbolImpl gKeyM { "M", 0x10, OIS::KC_M };
	KeySymbolImpl gKeyN { "N", 0x11, OIS::KC_N };
	KeySymbolImpl gKeyO { "O", 0x12, OIS::KC_O };
	KeySymbolImpl gKeyP { "P", 0x13, OIS::KC_P };
	KeySymbolImpl gKeyQ { "Q", 0x14, OIS::KC_Q };
	KeySymbolImpl gKeyR { "R", 0x15, OIS::KC_R };
	KeySymbolImpl gKeyS { "S", 0x16, OIS::KC_S };
	KeySymbolImpl gKeyT { "T", 0x17, OIS::KC_T };
	KeySymbolImpl gKeyU { "U", 0x18, OIS::KC_U };
	KeySymbolImpl gKeyV { "V", 0x19, OIS::KC_V };
	KeySymbolImpl gKeyW { "W", 0x1A, OIS::KC_W };
	KeySymbolImpl gKeyX { "X", 0x1B, OIS::KC_X };
	KeySymbolImpl gKeyY { "Y", 0x1C, OIS::KC_Y };
	KeySymbolImpl gKeyZ { "Z", 0x1D, OIS::KC_Z };

	// Digits
	KeySymbolImpl gKey1 { "1", 0x1E, OIS::KC_1 };
	KeySymbolImpl gKey2 { "2", 0x1F, OIS::KC_2 };
	KeySymbolImpl gKey3 { "3", 0x20, OIS::KC_3 };
	KeySymbolImpl gKey4 { "4", 0x21, OIS::KC_4 };
	KeySymbolImpl gKey5 { "5", 0x22, OIS::KC_5 };
	KeySymbolImpl gKey6 { "6", 0x23, OIS::KC_6 };
	KeySymbolImpl gKey7 { "7", 0x24, OIS::KC_7 };
	KeySymbolImpl gKey8 { "8", 0x25, OIS::KC_8 };
	KeySymbolImpl gKey9 { "9", 0x26, OIS::KC_9 };
	KeySymbolImpl gKey0 { "0", 0x27, OIS::KC_0 };

	// Control 0
	KeySymbolImpl gKeyEnter { "Enter", 0x28, OIS::KC_RETURN };
	KeySymbolImpl gKeyEscape { "Escape", 0x29, OIS::KC_ESCAPE };
	KeySymbolImpl gKeyBackspace { "Backspace", 0x2A, OIS::KC_BACK };
	KeySymbolImpl gKeyTab { "Tab", 0x2B, OIS::KC_TAB };

	// Misc Symbols
	KeySymbolImpl gKeySpace { "Space", 0x2C, OIS::KC_SPACE };
	KeySymbolImpl gKeyMinus { "-", 0x2D, OIS::KC_MINUS };
	KeySymbolImpl gKeyEquals { "=", 0x2E, OIS::KC_EQUALS };
	KeySymbolImpl gKeyLeftBracket { "[", 0x2F, OIS::KC_LBRACKET };
	KeySymbolImpl gKeyRightBracket { "]", 0x30, OIS::KC_RBRACKET };
	KeySymbolImpl gKeyBackslash { "\\", 0x31, OIS::KC_BACKSLASH };
	// TODO: KeySymbolImpl gKeyNumberSign { "#", 0x32, ? Non-US };
	KeySymbolImpl gKeySemicolon { ";", 0x33, OIS::KC_SEMICOLON };
	KeySymbolImpl gKeyApostrophe { "'", 0x34, OIS::KC_APOSTROPHE };
	KeySymbolImpl gKeyGraveAccent { "`", 0x35, OIS::KC_GRAVE };
	KeySymbolImpl gKeyComma { ",", 0x36, OIS::KC_COMMA };
	KeySymbolImpl gKeyPeriod { ".", 0x37, OIS::KC_PERIOD };
	KeySymbolImpl gKeyForwardSlash { "/", 0x38, OIS::KC_SLASH };

	// Control 1 and Function Keys 0
	KeySymbolImpl gKeyCapsLock { "Caps Lock", 0x39, OIS::KC_CAPITAL };
	KeySymbolImpl gKeyF01 { "F1", 0x3A, OIS::KC_F1 };
	KeySymbolImpl gKeyF02 { "F2", 0x3B, OIS::KC_F2 };
	KeySymbolImpl gKeyF03 { "F3", 0x3C, OIS::KC_F3 };
	KeySymbolImpl gKeyF04 { "F4", 0x3D, OIS::KC_F4 };
	KeySymbolImpl gKeyF05 { "F5", 0x3E, OIS::KC_F5 };
	KeySymbolImpl gKeyF06 { "F6", 0x3F, OIS::KC_F6 };
	KeySymbolImpl gKeyF07 { "F7", 0x40, OIS::KC_F7 };
	KeySymbolImpl gKeyF08 { "F8", 0x41, OIS::KC_F8 };
	KeySymbolImpl gKeyF09 { "F9", 0x42, OIS::KC_F9 };
	KeySymbolImpl gKeyF10 { "F10", 0x43, OIS::KC_F10 };
	KeySymbolImpl gKeyF11 { "F11", 0x44, OIS::KC_F11 };
	KeySymbolImpl gKeyF12 { "F12", 0x45, OIS::KC_F12 };

	// Note: Not the same as System Request, despite OIS classification.
	KeySymbolImpl gKeyPrintScreen { "Print Screen", 0x46, OIS::KC_SYSRQ };
	KeySymbolImpl gKeyScrollLock { "Scroll Lock", 0x47, OIS::KC_SCROLL };
	KeySymbolImpl gKeyPauseBreak { "Pause/Break", 0x48, OIS::KC_PAUSE };

	// Text Manipulation and Navigation Keys
	KeySymbolImpl gKeyInsert { "Insert", 0x49, OIS::KC_INSERT };
	KeySymbolImpl gKeyHome { "Home", 0x4A, OIS::KC_HOME };
	KeySymbolImpl gKeyPageUp { "Page Up", 0x4B, OIS::KC_PGUP };
	KeySymbolImpl gKeyDelete { "Delete", 0x4C, OIS::KC_DELETE };
	KeySymbolImpl gKeyEnd { "End", 0x4D, OIS::KC_END };
	KeySymbolImpl gKeyPageDown { "Page Down", 0x4E, OIS::KC_PGDOWN };

	// Arrow Keys
	KeySymbolImpl gKeyArrowRight { "\u2192", 0x4F, OIS::KC_RIGHT };
	KeySymbolImpl gKeyArrowLeft { "\u2190", 0x50, OIS::KC_LEFT };
	KeySymbolImpl gKeyArrowDown { "\u2193", 0x51, OIS::KC_DOWN };
	KeySymbolImpl gKeyArrowUp { "\u2191", 0x52, OIS::KC_UP };

	// Number Keypad 0
	KeySymbolImpl gKeyNumLock { "Num Lock", 0x53, OIS::KC_NUMLOCK };
	KeySymbolImpl gKeyNumForwardSlash { "Num /", 0x54, OIS::KC_DIVIDE };
	KeySymbolImpl gKeyNumAstrisk { "Num *", 0x55, OIS::KC_MULTIPLY };
	KeySymbolImpl gKeyNumMinus { "Num -", 0x56, OIS::KC_SUBTRACT };
	KeySymbolImpl gKeyNumPlus { "Num +", 0x57, OIS::KC_ADD };
	KeySymbolImpl gKeyNumEnter { "Num Enter", 0x58, OIS::KC_NUMPADENTER };
	KeySymbolImpl gKeyNum1 { "Num 1", 0x59, OIS::KC_NUMPAD1 };
	KeySymbolImpl gKeyNum2 { "Num 2", 0x5A, OIS::KC_NUMPAD2 };
	KeySymbolImpl gKeyNum3 { "Num 3", 0x5B, OIS::KC_NUMPAD3 };
	KeySymbolImpl gKeyNum4 { "Num 4", 0x5C, OIS::KC_NUMPAD4 };
	KeySymbolImpl gKeyNum5 { "Num 5", 0x5D, OIS::KC_NUMPAD5 };
	KeySymbolImpl gKeyNum6 { "Num 6", 0x5E, OIS::KC_NUMPAD6 };
	KeySymbolImpl gKeyNum7 { "Num 7", 0x5F, OIS::KC_NUMPAD7 };
	KeySymbolImpl gKeyNum8 { "Num 8", 0x60, OIS::KC_NUMPAD8 };
	KeySymbolImpl gKeyNum9 { "Num 9", 0x61, OIS::KC_NUMPAD9 };
	KeySymbolImpl gKeyNum0 { "Num 0", 0x62, OIS::KC_NUMPAD0 };
	KeySymbolImpl gKeyNumDot { "Num .", 0x63, OIS::KC_DECIMAL };

	// TODO: KeySymbolImpl gKeyBackSlash { ?, ALSO 0x64, ? Non-US };
	KeySymbolImpl gKeyMenu { "Menu", 0x65, OIS::KC_APPS };
	// Note: HID Usage ID 0x66 is not a real key.

	KeySymbolImpl gKeyNumEquals { "Num =", 0x67, OIS::KC_NUMPADEQUALS };

	// Functions Keys 1
	KeySymbolImpl gKeyF13 { "F13", 0x68, OIS::KC_F13 };
	KeySymbolImpl gKeyF14 { "F14", 0x69, OIS::KC_F14 };
	KeySymbolImpl gKeyF15 { "F15", 0x6A, OIS::KC_F15 };
	// TODO: KeySymbolImpl gKeyF16 { "F16", 0x6B, OIS::KC_F16 };
	// TODO: KeySymbolImpl gKeyF17 { "F17", 0x6C, OIS::KC_F17 };
	// TODO: KeySymbolImpl gKeyF18 { "F18", 0x6D, OIS::KC_F18 };
	// TODO: KeySymbolImpl gKeyF19 { "F19", 0x6E, OIS::KC_F19 };
	// TODO: KeySymbolImpl gKeyF20 { "F20", 0x6F, OIS::KC_F20 };
	// TODO: F21...F24

	// TODO: From HID: Execute, Help, Menu, Select
	// TODO: From HID: Stop, Again
	// TODO: From HID: Undo, Cut, Copy, Paste, Find

	// Volume Keys
	KeySymbolImpl gKeyVolumeMute { "Volume Mute", 0x7F, OIS::KC_MUTE };
	KeySymbolImpl gKeyVolumeUp { "Volume Up", 0x80, OIS::KC_VOLUMEUP };
	KeySymbolImpl gKeyVolumeDown { "Volume Down", 0x81, OIS::KC_VOLUMEDOWN };

	// TODO: From HID: Locking Caps Lock
	// TODO: From HID: Locking Num Lock
	// TODO: From HID: Locking Scroll Lock

	// Number Keypad 1
	KeySymbolImpl gKeyNumComma { "Num ,", 0x85, OIS::KC_NUMPADCOMMA };
	// TODO: From HID: Keypad Equal Sign?

	// TODO: From HID: International, LANG
	// TODO: Hangul (Korean script)
	// TODO: Hanja (Korean script)
	// TODO: Katakana (Japanese script)
	// TODO: Hiragana (Japanese script)
	// TODO: Zenkaku (Japanese full-width)
	// TODO: Hankaku (Japanese half-width)

	// TODO: From HID: Alernative Erase

	// TODO: KeySymbolImpl gKeySystemRequest { "System Request", 0x9A, OIS::KC_SYSREQ ? };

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
	KeySymbolImpl gKeyLeftControl { "Left Control", 0xE0, OIS::KC_LCONTROL };
	KeySymbolImpl gKeyLeftShift { "Left Shift", 0xE1, OIS::KC_LSHIFT };
	KeySymbolImpl gKeyLeftAlt { "Left Alt", 0xE2, OIS::KC_LMENU };
	KeySymbolImpl gKeyLeftOs { "Left OS", 0xE3, OIS::KC_LWIN };
	KeySymbolImpl gKeyRightControl { "Right Control", 0xE4, OIS::KC_RCONTROL };
	KeySymbolImpl gKeyRightShift { "Right Shift", 0xE5, OIS::KC_RSHIFT };
	KeySymbolImpl gKeyRightAlt { "Right Alt", 0xE6, OIS::KC_RMENU };
	KeySymbolImpl gKeyRightOs { "Right OS", 0xE7, OIS::KC_RWIN };

	// TODO: KeySymbolImpl gKeyMediaNext { "Media Next", Consumer 0xB5, ? };
	// TODO: KeySymbolImpl gKeyMediaPrevious { "Media Previous", Consumer 0xB6, ? };
	// TODO: KeySymbolImpl gKeyMediaPlayPause { "Media Play/Pause", Consumer 0xCD, ? };
	// TODO: KeySymbolImpl gKeyCalculator { "Calculator", Consumer 0x192, KC_CALCULATOR };
}

KeySymbol Keys::A { &gKeyA };
KeySymbol Keys::B { &gKeyB };
KeySymbol Keys::C { &gKeyC };
KeySymbol Keys::D { &gKeyD };
KeySymbol Keys::E { &gKeyE };
KeySymbol Keys::F { &gKeyF };
KeySymbol Keys::G { &gKeyG };
KeySymbol Keys::H { &gKeyH };
KeySymbol Keys::I { &gKeyI };
KeySymbol Keys::J { &gKeyJ };
KeySymbol Keys::K { &gKeyK };
KeySymbol Keys::L { &gKeyL };
KeySymbol Keys::M { &gKeyM };
KeySymbol Keys::N { &gKeyN };
KeySymbol Keys::O { &gKeyO };
KeySymbol Keys::P { &gKeyP };
KeySymbol Keys::Q { &gKeyQ };
KeySymbol Keys::R { &gKeyR };
KeySymbol Keys::S { &gKeyS };
KeySymbol Keys::T { &gKeyT };
KeySymbol Keys::U { &gKeyU };
KeySymbol Keys::V { &gKeyV };
KeySymbol Keys::W { &gKeyW };
KeySymbol Keys::X { &gKeyX };
KeySymbol Keys::Y { &gKeyY };
KeySymbol Keys::Z { &gKeyZ };

KeySymbol Keys::_0 { &gKey0 };
KeySymbol Keys::_1 { &gKey1 };
KeySymbol Keys::_2 { &gKey2 };
KeySymbol Keys::_3 { &gKey3 };
KeySymbol Keys::_4 { &gKey4 };
KeySymbol Keys::_5 { &gKey5 };
KeySymbol Keys::_6 { &gKey6 };
KeySymbol Keys::_7 { &gKey7 };
KeySymbol Keys::_8 { &gKey8 };
KeySymbol Keys::_9 { &gKey9 };

KeySymbol Keys::Enter { &gKeyEnter };
KeySymbol Keys::Escape { &gKeyEscape };
KeySymbol Keys::Backspace { &gKeyBackspace };
KeySymbol Keys::Tab { &gKeyTab };

KeySymbol Keys::Space { &gKeySpace };
KeySymbol Keys::Minus { &gKeyMinus };
KeySymbol Keys::Equals { &gKeyEquals };
KeySymbol Keys::LeftBracket { &gKeyLeftBracket };
KeySymbol Keys::RightBracket { &gKeyRightBracket };
KeySymbol Keys::Backslash { &gKeyBackslash };
KeySymbol Keys::Semicolon { &gKeySemicolon };
KeySymbol Keys::Apostrophe { &gKeyApostrophe };
KeySymbol Keys::GraveAccent { &gKeyGraveAccent };
KeySymbol Keys::Comma { &gKeyComma };
KeySymbol Keys::Period { &gKeyPeriod };
KeySymbol Keys::ForwardSlash { &gKeyForwardSlash };

KeySymbol Keys::CapsLock { &gKeyCapsLock };
KeySymbol Keys::F1 { &gKeyF01 };
KeySymbol Keys::F2 { &gKeyF02 };
KeySymbol Keys::F3 { &gKeyF03 };
KeySymbol Keys::F4 { &gKeyF04 };
KeySymbol Keys::F5 { &gKeyF05 };
KeySymbol Keys::F6 { &gKeyF06 };
KeySymbol Keys::F7 { &gKeyF07 };
KeySymbol Keys::F8 { &gKeyF08 };
KeySymbol Keys::F9 { &gKeyF09 };
KeySymbol Keys::F10 { &gKeyF10 };
KeySymbol Keys::F11 { &gKeyF11 };
KeySymbol Keys::F12 { &gKeyF12 };

KeySymbol Keys::PrintScreen { &gKeyPrintScreen };
KeySymbol Keys::ScrollLock { &gKeyScrollLock };
KeySymbol Keys::PauseBreak { &gKeyPauseBreak };

KeySymbol Keys::Insert { &gKeyInsert };
KeySymbol Keys::Home { &gKeyHome };
KeySymbol Keys::PageUp { &gKeyPageUp };
KeySymbol Keys::Delete { &gKeyDelete };
KeySymbol Keys::End { &gKeyEnd };
KeySymbol Keys::PageDown { &gKeyPageDown };

KeySymbol Keys::ArrowRight { &gKeyArrowRight };
KeySymbol Keys::ArrowLeft { &gKeyArrowLeft };
KeySymbol Keys::ArrowDown { &gKeyArrowDown };
KeySymbol Keys::ArrowUp { &gKeyArrowUp };

KeySymbol Keys::NumLock { &gKeyNumLock };
KeySymbol Keys::NumForwardSlash { &gKeyNumForwardSlash };
KeySymbol Keys::NumAstrisk { &gKeyNumAstrisk };
KeySymbol Keys::NumMinus { &gKeyNumMinus };
KeySymbol Keys::NumPlus { &gKeyNumPlus };
KeySymbol Keys::NumEnter { &gKeyNumEnter };
KeySymbol Keys::Num0 { &gKeyNum0 };
KeySymbol Keys::Num1 { &gKeyNum1 };
KeySymbol Keys::Num2 { &gKeyNum2 };
KeySymbol Keys::Num3 { &gKeyNum3 };
KeySymbol Keys::Num4 { &gKeyNum4 };
KeySymbol Keys::Num5 { &gKeyNum5 };
KeySymbol Keys::Num6 { &gKeyNum6 };
KeySymbol Keys::Num7 { &gKeyNum7 };
KeySymbol Keys::Num8 { &gKeyNum8 };
KeySymbol Keys::Num9 { &gKeyNum9 };
KeySymbol Keys::NumDot { &gKeyNumDot };

KeySymbol Keys::VolumeMute { &gKeyVolumeMute };
KeySymbol Keys::VolumeUp { &gKeyVolumeUp };
KeySymbol Keys::VolumeDown { &gKeyVolumeDown };

KeySymbol Keys::LeftControl { &gKeyLeftControl };
KeySymbol Keys::LeftShift { &gKeyLeftShift };
KeySymbol Keys::LeftAlt { &gKeyLeftAlt };
KeySymbol Keys::LeftOs { &gKeyLeftOs };
KeySymbol Keys::RightControl { &gKeyRightControl };
KeySymbol Keys::RightShift { &gKeyRightShift };
KeySymbol Keys::RightAlt { &gKeyRightAlt };
KeySymbol Keys::RightOs { &gKeyRightOs };
KeySymbol Keys::Menu { &gKeyMenu };
