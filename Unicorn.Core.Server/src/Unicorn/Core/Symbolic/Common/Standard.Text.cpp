#include "../../Symbolic/Common/Standard.Text.hpp"

#include "../../Symbolic/Common/detail/DefinitionMacros.hpp"

using namespace std;

using namespace Unicorn::Core::Symbolic::Common;

DEFINE_MEMBER(Standard, Text, "Text");

DEFINE_MEMBER(Standard::Text, UChar, "uchar");
DEFINE_MEMBER(Standard::Text, Unicode, "unicode");
DEFINE_MEMBER(Standard::Text, AChar, "achar");
DEFINE_MEMBER(Standard::Text, Ascii, "ascii");
DEFINE_MEMBER(Standard::Text, Utf8, "utf8");
DEFINE_MEMBER(Standard::Text, Utf16, "utf16");
DEFINE_MEMBER(Standard::Text, Utf32, "utf32");
