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

#ifndef Kros_Core_Symbolic_detail_DataClassManager_hpp
#define Kros_Core_Symbolic_detail_DataClassManager_hpp

#include <iostream>
#include <cupl/registries/registration.hpp>

namespace Kros::Core
{
	class DataClass;
	struct DataClassInfo;
	class ConceptClass;
}

namespace Kros::Core::detail
{
	class OpaqueManager;

	class DataClassManager
	{
		friend OpaqueManager;

		public:
			template <typename T>
			static cupl::registration<DataClass> Register(DataClass class_);

			template <typename T>
			static FiatDataClass ExportDataClass();
		private:
			template <typename D, typename DirectBasesTuple>
			struct DataClassBasesRegisterer;

			template <typename D, typename... Bases>
			struct DataClassBasesRegisterer<D, std::tuple<Bases...>>;

			template <typename D, typename Base, typename Enabled = void>
			struct DataClassBaseRegisterer;

			template <typename T>
			static DataClassInfo GenerateInfo();
	};
}

#include "FiatDataClass.hpp"
#include "ConceptClassManager.hpp"
#include "Kros/Core/Symbolic/DataClassInfo.hpp"
#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/detail/SymbolicTraits/Base.hpp"

namespace Kros::Core::detail
{
	template <typename D, typename... Bases>
	struct DataClassManager::DataClassBasesRegisterer<D, std::tuple<Bases...>>
	{
		inline static cupl::registration<DataClass> RegisterBases(DataClass dataClass)
		{
			return cupl::registration<DataClass> { DataClassBaseRegisterer<D, Bases>::RegisterBase(dataClass)... };
		}
	};

	template <typename D, typename Base>
	struct DataClassManager::DataClassBaseRegisterer<D, Base, std::enable_if_t<std::is_same_v<decltype(SymbolicTraits<Base>::GetType()), ConceptClass>>>
	{
		inline static cupl::registration<DataClass> RegisterBase(DataClass dataClass)
		{
			return
				cupl::registration<DataClass>
				{
					ConceptClassManager::RegisterConceptBaseOfDataClass<D, Base>(dataClass),
					DataClassBasesRegisterer<D, typename SymbolicTraits<Base>::DirectBases>::RegisterBases(dataClass)
				};
		}
	};

	template <typename D, typename Base, typename Enabled>
	struct DataClassManager::DataClassBaseRegisterer
	{
		inline static cupl::registration<DataClass> RegisterBase(DataClass dataClass)
		{
			return
				cupl::registration<DataClass>
				{
					DataClassBasesRegisterer<D, typename SymbolicTraits<Base>::DirectBases>::RegisterBases(dataClass)
				};
		}
	};

	template <typename T>
	inline cupl::registration<DataClass> DataClassManager::Register(DataClass class_)
	{
		return DataClassBasesRegisterer<T, typename SymbolicTraits<T>::DirectBases>::RegisterBases(std::move(class_));
	}

	template <typename T>
	inline FiatDataClass DataClassManager::ExportDataClass()
	{
		FiatDataClass class_ { SymbolicTraits<T>::GetSymbol(), SymbolicTraits<T>::GetInfo() };
		Register<T>(class_).detach();
		return class_;
	}

	template <typename T>
	inline DataClassInfo DataClassManager::GenerateInfo()
	{
		// TODO: Move this to Custom Symbolic Traits.
		std::set<ConceptClass> directConceptBases;
		ConceptClassManager::DirectBaseExtractor<typename SymbolicTraits<T>::DirectBases>::AddDirectBases(directConceptBases);
		auto&& canonicalFields = SymbolicTraits<T>::GetCanonicalFields();

		return DataClassInfo { .DirectConceptBases=std::move(directConceptBases), .CanonicalFields=std::unordered_set<Symbol>(std::make_move_iterator(canonicalFields.begin()), std::make_move_iterator(canonicalFields.end())) };
	}
}

#include "Kros/Core/Symbolic/SymbolicTraits.hpp"

#endif
