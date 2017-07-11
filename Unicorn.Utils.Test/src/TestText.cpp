#include <iostream>

#include "Unicorn/Utils/Text/any_text.hpp"
#include "Unicorn/Utils/Text/any_text_iterator.hpp"
#include "Unicorn/Utils/Text/utf.hpp"

#include "TestText.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

bool TestText()
{
	utf8 textUtf8 = u8"ABC!ÿΔא\u0E01\u0E49\r\nX";
	any_text_reference textAny = &textUtf8;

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
