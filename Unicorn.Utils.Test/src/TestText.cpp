#include <iostream>

#include "Unicorn/Utils/Text/any_text.hpp"
#include "Unicorn/Utils/Text/text_iterator.hpp"
#include "Unicorn/Utils/Text/utf.hpp"

#include "TestText.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

bool TestText()
{
	utf8 textUtf8 = u8"ABC!ÿΔא\u0E01\u0E49\r\nX";
	any_text textAny(&textUtf8);

	for (auto itr = textAny.begin(); itr != textAny.end(); itr.offset(segment_type::Character, 1))
	{
		cout << "Code Point: index" << itr.get_codepoint_index() << " " << itr.get_codepoint() << endl;
		cout << "Character:  index" << itr.get_character_index() << " " << itr.get_character().operator utf8() << endl;
		cout << "Line:       index" << itr.get_line_index() << endl;
		cout << "Line Char:  index" << itr.get_linechar_index() << endl;
	}

	return true;
}
