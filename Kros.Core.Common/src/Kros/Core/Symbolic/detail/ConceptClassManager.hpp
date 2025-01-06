#ifndef Kros_Core_Symbolic_detail_ConceptClassManager_hpp
#define Kros_Core_Symbolic_detail_ConceptClassManager_hpp

#include <any>
#include <iostream>
#include <Kros/Utils/registration.hpp>
#include <Kros/Utils/registry_map.hpp>
#include <Kros/Utils/registry_set.hpp>

namespace Kros::Core
{
	class Object;
	class ConceptClass;
	struct ConceptClassInfo;
	class DataClass;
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
					Utils::registration<DataClass> RegisterDataClass(DataClass class_);
				private:
					Utils::registry_map<DataClass, std::function<std::unique_ptr<T> (Object)>> mDataClassDeserializers;
					Utils::registry_map<std::type_index, std::function<Object (const T &)>> mDataClassSerializers;
				public:
					std::unique_ptr<T> Deserialize(Object obj);
					Object Serialize(const T& value);
			};

			static std::unordered_map<std::type_index, std::any> gConceptClassAdapters;

			static Utils::registry_set<std::type_index>& GetConceptClassTypes()
			{
				static Utils::registry_set<std::type_index> gConceptClassTypes;

				static boost::signals2::scoped_connection gConceptClassTypesRemovedConnection =
					gConceptClassTypes.connect_removed([](const auto& type) { return gConceptClassAdapters.erase(type); });

				return gConceptClassTypes;
			}

			template <typename D, typename C>
			static Utils::registration<D> RegisterConceptBaseOfDataClass(DataClass dataClass);

			template <typename T>
			static Utils::registration<std::type_index> RegisterConceptClassAdapter();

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
	Utils::registration<D> ConceptClassManager::RegisterConceptBaseOfDataClass(DataClass dataClass)
	{
		auto reg = RegisterConceptClassAdapter<C>();
		// TODO: Uh, what do we do with reg, combine it?
		return GetConceptClassAdapter<C>().RegisterDataClass(std::move(dataClass));
	}

	template <typename T>
	Utils::registration<std::type_index> ConceptClassManager::RegisterConceptClassAdapter()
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
		return *std::any_cast<ConceptClassAdapter<T>>(&gConceptClassAdapters.at(typeid(T)));
	}

	// TODO: Ensure that delete unique_ptr<T>(new D()) is safe.
	template <typename T>
	template <typename D>
	Utils::registration<DataClass> ConceptClassManager::ConceptClassAdapter<T>::RegisterDataClass(DataClass class_)
	{
		return
		Utils::registration<DataClass>
		{
			mDataClassDeserializers.emplace(class_, [](Object obj) { return std::make_unique<D>(object_cast<D>(std::move(obj))); }),
			mDataClassSerializers.emplace(typeid(D), [](const T& value) { return dynamic_cast<T>(value); })
		};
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
