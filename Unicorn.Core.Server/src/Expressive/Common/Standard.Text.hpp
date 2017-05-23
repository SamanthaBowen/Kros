#ifndef Unicorn_Core_Expressive_Common_Standard_Text_hpp
#define Unicorn_Core_Expressive_Common_Standard_Text_hpp

#include <memory>

#include "Standard.hpp"
#include "detail/DeclarationMacros.hpp"

namespace Unicorn
{
namespace Core
{
namespace Expressive
{
namespace Common
{
	namespace Standard
	{
		DECLARE_STANDARD_GLOBAL_NAMESPACE(Text)
		{
			DECLARE_GLOBAL_MEMBER(Text, UChar);
			DECLARE_GLOBAL_MEMBER(Text, Unicode);
			DECLARE_GLOBAL_MEMBER(Text, AChar);
			DECLARE_GLOBAL_MEMBER(Text, Ascii);
			DECLARE_GLOBAL_MEMBER(Text, Utf8);
			DECLARE_GLOBAL_MEMBER(Text, Utf16);
			DECLARE_GLOBAL_MEMBER(Text, Utf32);
		}
	}
}
}
}
}

#endif
