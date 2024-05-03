#ifndef Kros_Core_Symbolic_Standard_AccessLevels_hpp
#define Kros_Core_Symbolic_Standard_AccessLevels_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"

namespace Kros::Core
{
	class Function;

	namespace Standard
	{
		namespace PrivateAccess
		{
			Core::Subsymbol symbol();
			Core::Function value();
		}
	}
}

#include "Kros/Core/Symbolic/Function.hpp"

#endif
