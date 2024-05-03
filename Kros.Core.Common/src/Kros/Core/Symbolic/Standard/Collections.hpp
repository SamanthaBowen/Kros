#ifndef Kros_Core_Symbolic_Standard_Collections_hpp
#define Kros_Core_Symbolic_Standard_Collections_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/FiatDataClass.hpp"

namespace Kros::Core
{
	namespace Standard
	{
		namespace List
		{
			Subsymbol symbol();

			namespace OfObject
			{
				Core::FiatDataClass value();
			}

			Subsymbol symbolof_appendback();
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
