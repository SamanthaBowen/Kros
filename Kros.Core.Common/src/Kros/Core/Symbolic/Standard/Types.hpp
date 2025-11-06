#ifndef Kros_Core_Symbolic_Standard_Types_hpp
#define Kros_Core_Symbolic_Standard_Types_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		namespace ClassInfo
		{
			Core::Subsymbol symbol();
			
			namespace MemberOverrides { Core::Subsymbol symbol(); }
			namespace NonBaseFieldOverrides { Core::Subsymbol symbol(); }
		}

		namespace DataClass
		{
			Core::Subsymbol symbol();
			Core::FiatConceptClass value();
		}

		namespace FiatConceptClass
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace FiatDataClass
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}
	}
}

#endif
