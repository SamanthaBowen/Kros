#include <iostream>

#include "Unicorn/Utils/Text/any_text.hpp"
#include "Unicorn/Utils/Text/any_text_iterator.hpp"
#include "Unicorn/Utils/Text/utf.hpp"
#include "Unicorn/Utils/Text/is_mutable_text.hpp"

#include "TestText.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

bool TestText()
{
	utf8 textUtf8 = u8"ABC!ÿΔא\u0E01\u0E49\r\nX";
	//utf16 textUtf16 = u"ABC!ÿΔא\u0E01\u0E49\r\nX";
	//utf32 textUtf32 = U"ABC!ÿΔא\u0E01\u0E49\r\nX";
	const_any_text_reference textAny = &textUtf8;

	cout << "           const utf8   : " << is_mutable_text_v<const utf8> << endl;
	cout << "                 utf8   : " << is_mutable_text_v<utf8> << endl;
	cout << "                 utf8  &: " << is_mutable_text_v<utf8&> << endl;
	cout << "           const utf16  : " << is_mutable_text_v<const utf16> << endl;
	cout << "                 utf16  : " << is_mutable_text_v<utf16> << endl;
	cout << "                 utf16 &: " << is_mutable_text_v<utf16&> << endl;
	cout << "           const utf32  : " << is_mutable_text_v<const utf32> << endl;
	cout << "                 utf32 : " << is_mutable_text_v<utf32> << endl;
	cout << "                 utf32 &: " << is_mutable_text_v<utf32&> << endl;
	cout << "const_any_text_reference: " << is_mutable_text_v<const_any_text_reference> << endl;
	cout << "const any_text_reference: " << is_mutable_text_v<const any_text_reference> << endl;

	for (auto itr = textAny.begin(); itr != textAny.end(); itr.offset(segment_type::Character, 1))
	{
		cout << "[p" << itr.get_codepoint_index() << "] ";
		cout << "[c" << itr.get_character_index() << "] ";
		cout << "(" << itr.get_line_index() << ", ";
		cout << itr.get_linechar_index() << ") ";
		cout << itr.get_character().operator utf8() << endl;
	}

	return true;
}
