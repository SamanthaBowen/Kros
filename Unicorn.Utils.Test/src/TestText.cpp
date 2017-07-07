#include <iostream>
#include <boost/locale.hpp>

#include "Unicorn/Utils/Text/utf.hpp"

#include "TestText.hpp"

using namespace std;
using namespace Unicorn::Utils::Text;

bool TestText()
{
	boost::locale::generator gen;

	locale::global(gen("en_US"));

	utf8 text = u8"ABC!ÿΔא";

	for (auto itr = text.begin(); itr != text.end(); itr.offset(segment_type::CodePoint, 1))
	{
		cout << "Code Point Index: " << itr.get_codepoint_index() << endl;
		cout << "Character Index: " << itr.get_character_index() << endl;
		cout << "Character: \'" << itr.get_character() << "\'" << endl;
	}

	return true;
}
