#ifndef Kros_Core_Symbolic_detail_ClassManager_hpp
#define Kros_Core_Symbolic_detail_ClassManager_hpp

#include <iostream>
#include <Kros/Utils/registration.hpp>

#include "DataClassManager.hpp"
#include "ConceptClassManager.hpp"

namespace Kros::Core::detail
{
	class ClassManager
	{
		friend OpaqueManager;

		public:
			template <typename T>
			static FiatDataClass ExportDataClass()
			{
				return DataClassManager::ExportDataClass<T>();
			}

			template <typename T>
			static FiatConceptClass ExportConceptClass()
			{
				FiatConceptClass class_ { T::symbol(), ConceptClassManager::GenerateInfo<T>() };
				ConceptClassManager::RegisterConceptClassAdapter<T>(class_).detach();
				return class_;
			}
	};
}

#endif
