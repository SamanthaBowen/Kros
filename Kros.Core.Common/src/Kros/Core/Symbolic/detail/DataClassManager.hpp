#ifndef Kros_Core_Symbolic_detail_DataClassManager_hpp
#define Kros_Core_Symbolic_detail_DataClassManager_hpp

#include <iostream>
#include <Kros/Utils/registration.hpp>

#include "Kros/Core/Symbolic/Standard/Structures.hpp"

#include "ConceptClassManager.hpp"

namespace Kros::Core::detail
{
	class DataClassManager
	{
		friend OpaqueManager;

		public:
			template <typename T>
			static Utils::registration<DataClass> Register(DataClass class_)
			{
				return DataClassBasesRegisterer<T, typename T::direct_bases>::RegisterBases(std::move(class_));
			}

			template <typename T>
			static FiatDataClass ExportDataClass()
			{
				FiatDataClass class_ { T::symbol(), GenerateInfo<T>() };
				Register<T>(class_).detach();
				return class_;
			}
		private:
			template <typename D, typename DirectBasesTuple>
			struct DataClassBasesRegisterer;

			template <typename D, typename Base, typename Enabled = void>
			struct DataClassBaseRegisterer;

			template <typename D, typename... Bases>
			struct DataClassBasesRegisterer<D, std::tuple<Bases...>>
			{
				static Utils::registration<DataClass> RegisterBases(DataClass dataClass)
				{
					return Utils::registration<DataClass> { DataClassBaseRegisterer<D, Bases>::RegisterBase(dataClass)... };
				}
			};

			template <typename D, typename Base, typename Enabled>
			struct DataClassBaseRegisterer
			{
				static Utils::registration<DataClass> RegisterBase(DataClass dataClass)
				{
					return
						Utils::registration<DataClass>
						{
							DataClassBasesRegisterer<D, decltype(Base::direct_bases)>::RegisterBases(dataClass)
						};
				}
			};

			template <typename D, typename Base>
			struct DataClassBaseRegisterer<D, Base, std::enable_if_t<std::is_same_v<decltype(Base::symbolic_type()), ConceptClass>>>
			{
				static Utils::registration<DataClass> RegisterBase(DataClass dataClass)
				{
					return
						Utils::registration<DataClass>
						{
							ConceptClassManager::RegisterConceptBaseOfDataClass<D, Base>(dataClass),
							DataClassBasesRegisterer<D, decltype(Base::direct_bases)>::RegisterBases(dataClass)
						};
				}
			};

			template <typename T>
			static DataClassInfo GenerateInfo()
			{
				std::set<ConceptClass> directConceptBases;
				ConceptClassManager::DirectBaseExtractor<typename T::direct_bases>::AddDirectBases(directConceptBases);

				if constexpr (std::is_constructible_v<Struct, T> and std::is_constructible_v<T, Struct>)
					return DataClassInfo { std::move(directConceptBases), { Standard::Struct::symbol() } };
			}
	};
}

#endif
