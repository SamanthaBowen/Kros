#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_Custom_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_Custom_hpp

#include "Kros/Core/Symbolic/detail/ClassManager.hpp"
#include "Kros/Core/Symbolic/Standard/Structures.hpp"

#include "Base.hpp"

namespace Kros::Core
{
	class ConceptClass;
	class FiatConceptClass;
	class FiatDataClass;
}

namespace Kros::Core::detail
{
	template <typename T>
	struct SymbolicTraits
	<
		T,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(T::symbolic_type()), DataClass> and
			std::is_constructible_v<Struct, T> and std::is_constructible_v<T, Struct>
		>
	>
	{
		static_assert(has_full_symbolic_traits<Struct>::value);

		static T FromData(ObjectDataView data)
		{
			return T(object_cast<Struct>(data.GetFieldOverride(Standard::Struct::symbol())));
		}

		static ObjectData ToData(const T& obj)
		{
			return ObjectData(T::symbolic_type(), Standard::Struct::symbol(), Struct(obj));
		}
	};

	template <typename T>
	struct SymbolicTraits
	<
		T,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(T::symbolic_type()), ConceptClass>
		>
	>
	{
		static ObjectData ToData(const T& obj)
		{
			return ConceptClassManager::Serialize<T>(obj);
		}
	};

	template <typename T>
	struct SymbolicTraits
	<
		std::unique_ptr<T>,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(T::symbolic_type()), ConceptClass>
		>
	>
	{
		static std::unique_ptr<T> FromData(ObjectDataView data)
		{
			return ConceptClassManager::Deserialize<T>(std::move(data));
		}

		static ObjectData ToData(const std::unique_ptr<T>& obj)
		{
			return ConceptClassManager::Serialize<T>(*obj);
		}
	};
}

#endif
