#include "TestKeyboardBehavior.hpp"

#include "KeySymbols.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Input;

TestKeyboardBehavior::TestKeyboardBehavior()
{
	AddNumberOrSymbolKey(Keys::GraveAccent, "`", "~");
	AddNumberOrSymbolKey(Keys::_1, "1", "!", "¡", "¬");
	AddNumberOrSymbolKey(Keys::_2, "2", "@");
	AddNumberOrSymbolKey(Keys::_3, "3", "#");
	AddNumberOrSymbolKey(Keys::_4, "4", "$", "€");
	AddNumberOrSymbolKey(Keys::_5, "5", "%");
	AddNumberOrSymbolKey(Keys::_6, "6", "^");
	AddNumberOrSymbolKey(Keys::_7, "7", "&", "∧", "∩");
	AddNumberOrSymbolKey(Keys::_8, "8", "*", "×", "∙");
	AddNumberOrSymbolKey(Keys::_9, "9", "(");
	AddNumberOrSymbolKey(Keys::_0, "0", ")");
	AddNumberOrSymbolKey(Keys::Minus, "-", "_");
	AddNumberOrSymbolKey(Keys::Equals, "=", "+", "±");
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

	// TODO: Caps Lock
	AddLetterKey(Keys::A, "a", "A", "α", "∀");
	AddLetterKey(Keys::S, "s", "S", "σ", "∑");
	AddLetterKey(Keys::D, "q", "D", "δ", "Δ");
	AddLetterKey(Keys::F, "f", "F");
	AddLetterKey(Keys::G, "g", "G");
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
	AddLetterKey(Keys::N, "n", "N");
	AddLetterKey(Keys::M, "m", "M", "μ");
	AddNumberOrSymbolKey(Keys::Comma, ",", "<");
	AddNumberOrSymbolKey(Keys::Period, ".", ">");
	AddNumberOrSymbolKey(Keys::ForwardSlash, "/", "?");
	AddLevelModifierKey(Keys::RightShift, "Shift", "\u21E7", 1);
}
