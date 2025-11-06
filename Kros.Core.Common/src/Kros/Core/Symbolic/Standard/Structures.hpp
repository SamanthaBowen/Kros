#ifndef Kros_Core_Symbolic_Standard_Structures_hpp
#define Kros_Core_Symbolic_Standard_Structures_hpp

namespace Kros::Core
{
	class Subsymbol;
	class FiatDataClass;

	namespace Standard
	{
		namespace Struct
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}
	}
}

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

#endif
