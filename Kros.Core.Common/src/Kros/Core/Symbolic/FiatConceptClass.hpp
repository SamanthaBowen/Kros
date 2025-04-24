#ifndef Kros_Core_Symbolic_FiatConceptClass_hpp
#define Kros_Core_Symbolic_FiatConceptClass_hpp

#include "detail/FiatConceptClass.hpp"
#include "detail/ClassManager.hpp"

namespace Kros::Core
{
	template <typename T>
	FiatConceptClass FiatConceptClass::Export()
	{
		return detail::ClassManager::ExportConceptClass<T>();
	}
}

#endif
