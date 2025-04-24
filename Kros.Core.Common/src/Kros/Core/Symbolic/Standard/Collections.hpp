#ifndef Kros_Core_Symbolic_Standard_Collections_hpp
#define Kros_Core_Symbolic_Standard_Collections_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		namespace List
		{
			Core::Subsymbol symbol();

			namespace OfObject
			{
				Core::FiatDataClass value();
			}

			Core::Subsymbol symbolof_appendback();
		}

		namespace Multiset
		{
			Core::Subsymbol symbol();

			// TODO: only for OfObject
			Core::FiatDataClass value();
		}
	}
}

#endif
