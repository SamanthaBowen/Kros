#ifndef Kros_Core_Symbolic_FiatDataClass_hpp
#define Kros_Core_Symbolic_FiatDataClass_hpp

#include "detail/FiatDataClass.hpp"
#include "detail/ClassManager.hpp"

namespace Kros::Core
{
	template <typename T>
	FiatDataClass FiatDataClass::Export()
	{
		return detail::ClassManager::ExportDataClass<T>();
	}
}

#endif
