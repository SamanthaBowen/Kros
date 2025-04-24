#ifndef Kros_Core_Symbolic_Standard_Functions_hpp
#define Kros_Core_Symbolic_Standard_Functions_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		namespace Lambda
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Body { Core::Subsymbol symbol(); }
		}

		namespace IntrinsicFunc
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace ReturnProc
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();

			namespace Result { Core::Subsymbol symbol(); }
		}
	}
}

#endif
