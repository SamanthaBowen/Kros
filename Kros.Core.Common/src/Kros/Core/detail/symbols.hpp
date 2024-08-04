#ifndef Kros_Core_Symbolic_detail_symbols_hpp
#define Kros_Core_Symbolic_detail_symbols_hpp

#include "Kros/Core/Symbolic/Symbol.hpp"

namespace Kros::Core::detail
{
	namespace symbols
	{
		namespace Context
		{
			Symbol symbol();

			namespace AppInstance { Symbol symbol(); }
			namespace Domain { Symbol symbol(); }
		}

		namespace Domain
		{
			Symbol symbol();
		}

		namespace AppInstance
		{
			Symbol symbol();

			namespace Domain { Symbol symbol(); }
		}

		namespace Runtime
		{
			Symbol symbol();

			namespace AppInstance { Symbol symbol(); }
		}
	}
}

#endif
