/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
