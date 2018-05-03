#include "TestKeyboardBehavior.hpp"

#include "KeySymbols.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;

TestKeyboardBehavior::TestKeyboardBehavior()
{
	AddNumberOrSymbolKey(Keys::GraveAccent, "`", "~");
	AddNumberOrSymbolKey(Keys::_1, "1", "!", "¬", "¡");
	AddNumberOrSymbolKey(Keys::_2, "2", "@");
	AddNumberOrSymbolKey(Keys::_3, "3", "#");
	AddNumberOrSymbolKey(Keys::_4, "4", "$", "€");
	AddNumberOrSymbolKey(Keys::_5, "5", "%");
	AddNumberOrSymbolKey(Keys::_6, "6", "^");
	AddNumberOrSymbolKey(Keys::_7, "7", "&", "∧", "∩");
	AddNumberOrSymbolKey(Keys::_8, "8", "*", "×", "∙");
	AddNumberOrSymbolKey(Keys::_9, "9", "(");
	AddNumberOrSymbolKey(Keys::_0, "0", ")", "∅");
	AddNumberOrSymbolKey(Keys::Minus, "-", "_");
	AddNumberOrSymbolKey(Keys::Equals, "=", "+", "≈", "±");
	AddEraseKey(Keys::Backspace, "Backspace", "\u232B", ContentDirection::Previous);

	AddSpecialInsertKey(Keys::Tab, "Tab", "\u21B9", "\t");
	AddLetterKey(Keys::Q, "q", "Q");
	AddLetterKey(Keys::W, "w", "W");
	AddLetterKey(Keys::E, "e", "E", "∈", "∃");
	AddLetterKey(Keys::R, "r", "R");
	AddLetterKey(Keys::T, "t", "T", "θ", "τ");
	AddLetterKey(Keys::Y, "y", "Y");
	AddLetterKey(Keys::U, "u", "U");
	AddLetterKey(Keys::I, "i", "I", "∞", "∫");
	AddLetterKey(Keys::O, "o", "O", "ω", "Ω");
	AddLetterKey(Keys::P, "p", "P", "π", "∏");
	AddNumberOrSymbolKey(Keys::LeftBracket, "[", "{");
	AddNumberOrSymbolKey(Keys::RightBracket, "]", "}");
	AddNumberOrSymbolKey(Keys::Backslash, "\\", "|", "∨", "∪");

	AddLevelLockKey(Keys::CapsLock, "Caps Lock", "\u21EA", KeyLevelLevelLockBehavior::LockType::Caps);
	AddLetterKey(Keys::A, "a", "A", "α", "∀");
	AddLetterKey(Keys::S, "s", "S", "σ", "∑");
	AddLetterKey(Keys::D, "d", "D", "δ", "Δ");
	AddLetterKey(Keys::F, "f", "F");
	AddLetterKey(Keys::G, "g", "G", "γ", "Γ");
	AddLetterKey(Keys::H, "h", "H");
	AddLetterKey(Keys::J, "j", "J");
	AddLetterKey(Keys::K, "k", "K");
	AddLetterKey(Keys::L, "l", "L", "λ");
	AddNumberOrSymbolKey(Keys::Semicolon, ";", ":");
	AddNumberOrSymbolKey(Keys::Apostrophe, "'", "\"");
	AddSpecialInsertKey(Keys::Enter, "Enter", "\u21B5", "\n");

	AddLevelModifierKey(Keys::LeftShift, "Shift", "\u21E7", 1);
	AddLetterKey(Keys::Z, "z", "Z");
	AddLetterKey(Keys::X, "x", "X");
	AddLetterKey(Keys::C, "c", "C", "©");
	AddLetterKey(Keys::V, "v", "V");
	AddLetterKey(Keys::B, "b", "B", "β");
	AddLetterKey(Keys::N, "n", "N", "ñ", "Ñ");
	AddLetterKey(Keys::M, "m", "M", "μ");
	AddNumberOrSymbolKey(Keys::Comma, ",", "<", "≤");
	AddNumberOrSymbolKey(Keys::Period, ".", ">", "≥");
	AddNumberOrSymbolKey(Keys::ForwardSlash, "/", "?", "÷", "¿");
	AddLevelModifierKey(Keys::RightShift, "Shift", "\u21E7", 1);

	// TODO: Left Control
	// TODO: Left OS, Left Alt
	AddNumberOrSymbolKey(Keys::Space, " ");
	AddLevelModifierKey(Keys::RightAlt, "AltGr", "\u2387\u2325", 2);
	// TODO: Right Control

	// TODO: Insert/Overwrite Mode
	AddCaretNavigationKey(Keys::Home, "Home", "\u21E4", ContentDirection::Previous, TextUnit::Document);
	AddCaretNavigationKey(Keys::PageUp, "PgUp", "\u21F1", ContentDirection::PreviousLine, TextUnit::Document);
	AddEraseKey(Keys::Delete, "Delete", "\u2326", ContentDirection::Next);
	AddCaretNavigationKey(Keys::End, "End", "\u21E5", ContentDirection::Next, TextUnit::Document);
	AddCaretNavigationKey(Keys::PageDown, "PgDn", "\u21F2", ContentDirection::NextLine, TextUnit::Document);

	AddCaretNavigationKey(Keys::ArrowUp, "\u2191", nullopt, ContentDirection::Up, TextUnit::Character);
	AddCaretNavigationKey(Keys::ArrowLeft, "\u2190", nullopt, ContentDirection::Left, TextUnit::Character);
	AddCaretNavigationKey(Keys::ArrowDown, "\u2193", nullopt, ContentDirection::Down, TextUnit::Character);
	AddCaretNavigationKey(Keys::ArrowRight, "\u2192", nullopt, ContentDirection::Right, TextUnit::Character);

	AddLevelLockKey(Keys::NumLock, "Num Lock", "\u21ED", KeyLevelLevelLockBehavior::LockType::Num);
	AddNumberOrSymbolKey(Keys::NumForwardSlash, "/", "÷");
	AddNumberOrSymbolKey(Keys::NumAstrisk, "*", "×", "∙");
	AddNumberOrSymbolKey(Keys::NumMinus, "-");
	AddNumberOrSymbolKey(Keys::NumPlus, "+");
	AddSpecialInsertKey(Keys::NumEnter, "Enter", nullopt, "\n");

	AddNumCaretNavigationKey(Keys::Num7, "7", "Home", ContentDirection::Previous, TextUnit::Document);
	AddNumCaretNavigationKey(Keys::Num8, "8", "\u2191", ContentDirection::Up, TextUnit::Character);
	AddNumCaretNavigationKey(Keys::Num9, "9", "PgUp", ContentDirection::PreviousLine, TextUnit::Document);
	AddNumCaretNavigationKey(Keys::Num4, "4", "\u2190", ContentDirection::Left, TextUnit::Character);
	AddNumNullKey(Keys::Num5, "5");
	AddNumCaretNavigationKey(Keys::Num6, "6", "\u2192", ContentDirection::Right, TextUnit::Character);
	AddNumCaretNavigationKey(Keys::Num1, "1", "End", ContentDirection::Next, TextUnit::Document);
	AddNumCaretNavigationKey(Keys::Num2, "2", "\u2193", ContentDirection::Down, TextUnit::Character);
	AddNumCaretNavigationKey(Keys::Num3, "3", "PgDn", ContentDirection::NextLine, TextUnit::Document);
	AddNumNullKey(Keys::Num0, "0");
	AddNumEraseKey(Keys::NumDot, ".", "Delete", ContentDirection::Next);
}
