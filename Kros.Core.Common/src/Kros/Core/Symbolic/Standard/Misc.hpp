#ifndef Kros_Core_Symbolic_Standard_Misc_hpp
#define Kros_Core_Symbolic_Standard_Misc_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		namespace Void
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace RootObject
		{
			Core::Subsymbol symbol();
			Core::FiatDataClass value();
		}

		namespace Nullable
		{
			Core::Subsymbol symbol();

			namespace OfNever
			{
				Core::FiatDataClass value();
			}
		}

		namespace MapEntry
		{
			Core::Subsymbol symbol();

			namespace OfObjectOfObject
			{
				Core::FiatDataClass value();
			}

			namespace Key { Core::Subsymbol symbol(); }
			namespace Value { Core::Subsymbol symbol(); }
		}
	}
}

#endif
