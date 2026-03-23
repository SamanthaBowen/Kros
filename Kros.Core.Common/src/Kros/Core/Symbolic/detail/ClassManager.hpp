#ifndef Kros_Core_Symbolic_detail_ClassManager_hpp
#define Kros_Core_Symbolic_detail_ClassManager_hpp

#include <iostream>
#include <cupl/registries/registration.hpp>

namespace Kros::Core
{
	class FiatDataClass;
	class FiatConceptClass;
}

namespace Kros::Core::detail
{
	class ClassManager
	{
		public:
			template <typename T>
			static FiatDataClass ExportDataClass();

			template <typename T>
			static FiatConceptClass ExportConceptClass();
	};
}

#include "DataClassManager.hpp"
#include "ConceptClassManager.hpp"
#include "FiatConceptClass.hpp"
#include "FiatDataClass.hpp"

namespace Kros::Core::detail
{
	template <typename T>
	inline FiatDataClass ClassManager::ExportDataClass()
	{
		return DataClassManager::ExportDataClass<T>();
	}

	template <typename T>
	inline FiatConceptClass ClassManager::ExportConceptClass()
	{
		FiatConceptClass class_ { T::symbol(), ConceptClassManager::GenerateInfo<T>() };
		ConceptClassManager::RegisterConceptClassAdapter<T>().detach();
		return class_;
	}
}

#endif
