#ifndef Kros_Core_Symbolic_Standard_Text_hpp
#define Kros_Core_Symbolic_Standard_Text_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		namespace TextCodepoint
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Text
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}
	}
}

#endif
