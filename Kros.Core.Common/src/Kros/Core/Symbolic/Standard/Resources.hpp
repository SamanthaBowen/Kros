#ifndef Kros_Core_Symbolic_Standard_Resources_hpp
#define Kros_Core_Symbolic_Standard_Resources_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		namespace Uri
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace AsciiUri { Core::Subsymbol symbol(); }
		}

		namespace Uuid
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}
	}
}

#endif
