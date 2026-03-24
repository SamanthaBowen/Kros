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

#ifndef Kros_Core_Symbolic_detail_ConceptClassManager_hpp
#define Kros_Core_Symbolic_detail_ConceptClassManager_hpp

#include <iostream>
#include <set>
#include <unordered_map>

#include <cupl/registries/registration.hpp>
#include <cupl/registries/registry_map.hpp>
#include <cupl/registries/registry_set.hpp>

#include <Kros/Utils/move_only_any.hpp>

#include "Kros/Core/Symbolic/DataClass.hpp"

namespace Kros::Core
{
	class Object;
	class ConceptClass;
	struct ConceptClassInfo;
}

namespace Kros::Core::detail
{
	class ClassManager;
	class DataClassManager;

	class ConceptClassManager
	{
		friend ClassManager;
		friend DataClassManager;

		public:
			template <typename T>
			static std::unique_ptr<T> Deserialize(Object obj);

			template <typename T>
			static Object Serialize(const T& value);
		private:
			template <typename T>
			class ConceptClassAdapter
			{
				public:
					template <typename D>
					cupl::registration<DataClass> RegisterDataClass(DataClass class_);
				private:
					cupl::registry_set<DataClass> mDataClasses;
					std::unordered_map<DataClass, std::type_index> mDataClassTypes;
					std::unordered_map<DataClass, std::function<std::unique_ptr<T> (Object)>> mDataClassDeserializers;
					std::unordered_map<std::type_index, std::function<Object (const T &)>> mDataClassSerializers;
					boost::signals2::scoped_connection mDataClassDeregisteredConnection;
				public:
					inline ConceptClassAdapter()
					{
						mDataClassDeregisteredConnection =
						mDataClasses.connect_removed
						(
							[this](const auto& key)
							{
								mDataClassSerializers.erase(mDataClassTypes.at(key));
								mDataClassDeserializers.erase(key);
								mDataClassTypes.erase(key);
							}
						);
					}

					std::unique_ptr<T> Deserialize(Object obj);
					Object Serialize(const T& value);
			};

			static std::unordered_map<std::type_index, Utils::move_only_any> gConceptClassAdapters;

			static cupl::registry_set<std::type_index>& GetConceptClassTypes()
			{
				static cupl::registry_set<std::type_index> gConceptClassTypes;

				static boost::signals2::scoped_connection gConceptClassTypesRemovedConnection =
					gConceptClassTypes.connect_removed([](const auto& type) { return gConceptClassAdapters.erase(type); });

				return gConceptClassTypes;
			}

			template <typename D, typename C>
			static cupl::registration<DataClass> RegisterConceptBaseOfDataClass(DataClass dataClass);

			template <typename T>
			static cupl::registration<std::type_index> RegisterConceptClassAdapter();

			template <typename T>
			static ConceptClassAdapter<T>& GetConceptClassAdapter();

			template <typename T, typename Enable = void>
			struct DirectBasesOf
			{
				using direct_bases = std::tuple<>;
			};

			template <typename T>
			struct DirectBasesOf<T, std::void_t<typename T::direct_bases>>
			{
				using direct_bases = typename T::direct_bases;
			};

			template <typename T>
			struct DirectBaseExtractor;

			template <typename T>
			static void AddAsDirectBases(std::set<ConceptClass>& directBases)
			{
				if constexpr (std::is_convertible_v<decltype(T::symbolic_type()), ConceptClass>)
					directBases.insert(T::symbolic_type());
				else
					DirectBaseExtractor<typename DirectBasesOf<T>::direct_bases>::AddDirectBases(directBases);
			}

			template <typename... Bases>
			struct DirectBaseExtractor<std::tuple<Bases...>>
			{
				static void AddDirectBases(std::set<ConceptClass>& directBases)
				{
					(AddAsDirectBases<Bases>(directBases), ...);
				}
			};

			template <typename T>
			static ConceptClassInfo GenerateInfo();
	};
}

#include "Kros/Core/Symbolic/Object.hpp"

namespace Kros::Core::detail
{
	template <typename T>
	std::unique_ptr<T> ConceptClassManager::Deserialize(Object obj)
	{
		return GetConceptClassAdapter<T>().Deserialize(std::move(obj));
	}

	template <typename T>
	Object ConceptClassManager::Serialize(const T& value)
	{
		return GetConceptClassAdapter<T>().Serialize(value);
	}

	template <typename D, typename C>
	cupl::registration<DataClass> ConceptClassManager::RegisterConceptBaseOfDataClass(DataClass dataClass)
	{
		auto reg = RegisterConceptClassAdapter<C>();
		return cupl::registration<DataClass> { GetConceptClassAdapter<C>().template RegisterDataClass<D>(std::move(dataClass)), std::move(reg) };
	}

	template <typename T>
	cupl::registration<std::type_index> ConceptClassManager::RegisterConceptClassAdapter()
	{
		std::type_index type = typeid(T);
		auto result = GetConceptClassTypes().insert(type);

		// TODO: This might not be thread-safe.
		if (!gConceptClassAdapters.count(type))
			gConceptClassAdapters.emplace(type, ConceptClassAdapter<T>());

		return result;
	}

	template <typename T>
	ConceptClassManager::ConceptClassAdapter<T>& ConceptClassManager::GetConceptClassAdapter()
	{
		return *any_cast<ConceptClassAdapter<T>>(&gConceptClassAdapters.at(typeid(T)));
	}

	// TODO: Ensure that delete unique_ptr<T>(new D()) is safe.
	template <typename T>
	template <typename D>
	cupl::registration<DataClass> ConceptClassManager::ConceptClassAdapter<T>::RegisterDataClass(DataClass class_)
	{
		auto registration = mDataClasses.insert(class_);
		const std::type_index type = typeid(D);

		mDataClassTypes.emplace(class_, type);
		mDataClassDeserializers.emplace(class_, [](Object obj) { return std::make_unique<D>(object_cast<D>(std::move(obj))); }),
		mDataClassSerializers.emplace(type, [](const T& value) { return dynamic_cast<const D&>(value); });

		return registration;
	}

	template <typename T>
	std::unique_ptr<T> ConceptClassManager::ConceptClassAdapter<T>::Deserialize(Object obj)
	{
		auto dataClass = obj.GetDataClass();
		return mDataClassDeserializers.at(std::move(dataClass))(std::move(obj));
	}

	template <typename T>
	Object ConceptClassManager::ConceptClassAdapter<T>::Serialize(const T& value)
	{
		return mDataClassSerializers.at(typeid(value))(value);
	}
}

#include "Kros/Core/Symbolic/ConceptClassInfo.hpp"

namespace Kros::Core::detail
{
	template <typename T>
	ConceptClassInfo ConceptClassManager::GenerateInfo()
	{
		std::set<ConceptClass> directBases;
		DirectBaseExtractor<typename DirectBasesOf<T>::direct_bases>::AddDirectBases(directBases);

		return ConceptClassInfo { std::move(directBases) };
	}
}

#endif
