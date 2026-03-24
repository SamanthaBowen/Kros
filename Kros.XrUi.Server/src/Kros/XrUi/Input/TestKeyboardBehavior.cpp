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

#include "TestKeyboardBehavior.hpp"

#include <Kros/Aux/Input/Components/Keyboard.hpp>

using namespace std;
using namespace Kros::Utils::Text;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Input;

TestKeyboardBehavior::TestKeyboardBehavior()
{
	AddNumberOrSymbolKey(Keyboard::GraveAccent, "`", "~");
	AddNumberOrSymbolKey(Keyboard::_1, "1", "!", "¬", "¡");
	AddNumberOrSymbolKey(Keyboard::_2, "2", "@");
	AddNumberOrSymbolKey(Keyboard::_3, "3", "#");
	AddNumberOrSymbolKey(Keyboard::_4, "4", "$", "€");
	AddNumberOrSymbolKey(Keyboard::_5, "5", "%");
	AddNumberOrSymbolKey(Keyboard::_6, "6", "^");
	AddNumberOrSymbolKey(Keyboard::_7, "7", "&", "∧", "∩");
	AddNumberOrSymbolKey(Keyboard::_8, "8", "*", "×", "∙");
	AddNumberOrSymbolKey(Keyboard::_9, "9", "(");
	AddNumberOrSymbolKey(Keyboard::_0, "0", ")", "∅");
	AddNumberOrSymbolKey(Keyboard::Minus, "-", "_");
	AddNumberOrSymbolKey(Keyboard::Equals, "=", "+", "≈", "±");
	AddEraseKey(Keyboard::Backspace, "Backspace", "\u232B", Layout::Direction::Previous); // '\b'

	AddSpecialInsertKey(Keyboard::Tab, "Tab", "\u21B9", "\t");
	AddLetterKey(Keyboard::Q, "q", "Q");
	AddLetterKey(Keyboard::W, "w", "W");
	AddLetterKey(Keyboard::E, "e", "E", "∈", "∃");
	AddLetterKey(Keyboard::R, "r", "R");
	AddLetterKey(Keyboard::T, "t", "T", "θ", "τ");
	AddLetterKey(Keyboard::Y, "y", "Y");
	AddLetterKey(Keyboard::U, "u", "U");
	AddLetterKey(Keyboard::I, "i", "I", "∞", "∫");
	AddLetterKey(Keyboard::O, "o", "O", "ω", "Ω");
	AddLetterKey(Keyboard::P, "p", "P", "π", "∏");
	AddNumberOrSymbolKey(Keyboard::LeftBracket, "[", "{");
	AddNumberOrSymbolKey(Keyboard::RightBracket, "]", "}");
	AddNumberOrSymbolKey(Keyboard::Backslash, "\\", "|", "∨", "∪");

	AddLevelLockKey(Keyboard::CapsLock, "Caps Lock", "\u21EA", LevelLockKeyBehavior::LockType::Caps);
	AddLetterKey(Keyboard::A, "a", "A", "α", "∀");
	AddLetterKey(Keyboard::S, "s", "S", "σ", "∑");
	AddLetterKey(Keyboard::D, "d", "D", "δ", "Δ");
	AddLetterKey(Keyboard::F, "f", "F");
	AddLetterKey(Keyboard::G, "g", "G", "γ", "Γ");
	AddLetterKey(Keyboard::H, "h", "H");
	AddLetterKey(Keyboard::J, "j", "J");
	AddLetterKey(Keyboard::K, "k", "K");
	AddLetterKey(Keyboard::L, "l", "L", "λ");
	AddNumberOrSymbolKey(Keyboard::Semicolon, ";", ":");
	AddNumberOrSymbolKey(Keyboard::Apostrophe, "'", "\"");
	AddSpecialInsertKey(Keyboard::Enter, "Enter", "↵", "\n");

	AddLevelModifierKey(Keyboard::LeftShift, "Shift", "\u21E7", 1);
	AddLetterKey(Keyboard::Z, "z", "Z");
	AddLetterKey(Keyboard::X, "x", "X");
	AddLetterKey(Keyboard::C, "c", "C", "©");
	AddLetterKey(Keyboard::V, "v", "V");
	AddLetterKey(Keyboard::B, "b", "B", "β");
	AddLetterKey(Keyboard::N, "n", "N", "ñ", "Ñ");
	AddLetterKey(Keyboard::M, "m", "M", "μ");
	AddNumberOrSymbolKey(Keyboard::Comma, ",", "<", "≤");
	AddNumberOrSymbolKey(Keyboard::Period, ".", ">", "≥");
	AddNumberOrSymbolKey(Keyboard::ForwardSlash, "/", "?", "÷", "¿");
	AddLevelModifierKey(Keyboard::RightShift, "Shift", "\u21E7", 1);

	AddControlKey(Keyboard::LeftControl);

	// TODO: Left OS, Left Alt
	AddNullKey(Keyboard::LeftOs);
	AddNullKey(Keyboard::LeftAlt);

	AddNumberOrSymbolKey(Keyboard::Space, " ");
	AddLevelModifierKey(Keyboard::RightAlt, "AltGr", "\u2387\u2325", 2);
	AddControlKey(Keyboard::RightControl);

	// TODO: Insert/Overwrite Mode
	AddNullKey(Keyboard::Insert);

	AddCaretNavigationKey(Keyboard::Home, "Home", "\u21E4", Layout::Direction::Previous, TextUnit::Document);
	AddCaretNavigationKey(Keyboard::PageUp, "PgUp", "\u21F1", Layout::Direction::PreviousLine, TextUnit::Document);
	AddEraseKey(Keyboard::Delete, "Delete", "\u2326", Layout::Direction::Next); // '\x7F'
	AddCaretNavigationKey(Keyboard::End, "End", "\u21E5", Layout::Direction::Next, TextUnit::Document);
	AddCaretNavigationKey(Keyboard::PageDown, "PgDn", "\u21F2", Layout::Direction::NextLine, TextUnit::Document);

	AddCaretNavigationKey(Keyboard::ArrowUp, "\u2191", nullopt, Layout::Direction::Up, TextUnit::Character);
	AddCaretNavigationKey(Keyboard::ArrowLeft, "\u2190", nullopt, Layout::Direction::Left, TextUnit::Character);
	AddCaretNavigationKey(Keyboard::ArrowDown, "\u2193", nullopt, Layout::Direction::Down, TextUnit::Character);
	AddCaretNavigationKey(Keyboard::ArrowRight, "\u2192", nullopt, Layout::Direction::Right, TextUnit::Character);

	AddLevelLockKey(Keyboard::NumLock, "Num Lock", "\u21ED", LevelLockKeyBehavior::LockType::Num);
	AddNumberOrSymbolKey(Keyboard::NumForwardSlash, "/", "÷");
	AddNumberOrSymbolKey(Keyboard::NumAstrisk, "*", "×", "∙");
	AddNumberOrSymbolKey(Keyboard::NumMinus, "-");
	AddNumberOrSymbolKey(Keyboard::NumPlus, "+");
	AddSpecialInsertKey(Keyboard::NumEnter, "Enter", "↲", "\n"); // '\r'

	AddNumCaretNavigationKey(Keyboard::Num7, "7", "Home", "\u21E4", Layout::Direction::Previous, TextUnit::Document);
	AddNumCaretNavigationKey(Keyboard::Num8, "8", "\u2191", "\u2191", Layout::Direction::Up, TextUnit::Character);
	AddNumCaretNavigationKey(Keyboard::Num9, "9", "PgUp", "\u21F1", Layout::Direction::PreviousLine, TextUnit::Document);
	AddNumCaretNavigationKey(Keyboard::Num4, "4", "\u2190", "\u2190", Layout::Direction::Left, TextUnit::Character);
	AddNumNullKey(Keyboard::Num5, "5");
	AddNumCaretNavigationKey(Keyboard::Num6, "6", "\u2192", "\u2192", Layout::Direction::Right, TextUnit::Character);
	AddNumCaretNavigationKey(Keyboard::Num1, "1", "End", "\u21E5", Layout::Direction::Next, TextUnit::Document);
	AddNumCaretNavigationKey(Keyboard::Num2, "2", "\u2193", "\u2193", Layout::Direction::Down, TextUnit::Character);
	AddNumCaretNavigationKey(Keyboard::Num3, "3", "PgDn", "\u21F2", Layout::Direction::NextLine, TextUnit::Document);
	AddNumNullKey(Keyboard::Num0, "0");
	AddNumEraseKey(Keyboard::NumDot, ".", "Delete", "\u2326", Layout::Direction::Next);
}
