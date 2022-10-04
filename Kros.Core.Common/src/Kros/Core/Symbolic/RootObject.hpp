#ifndef Kros_Core_Symbolic_RootObject_hpp
#define Kros_Core_Symbolic_RootObject_hpp

#include "FiatDataClass.hpp"

namespace Kros::Core
{
	struct RootObject
	{
		static FiatDataClass GetSymbolicType();
	};
};

#endif
