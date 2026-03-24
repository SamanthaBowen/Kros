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

#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_GeneratedDataClass_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_GeneratedDataClass_hpp

#include <map>
#include <set>

#include "Base.hpp"

namespace Kros::Core
{
	class Object;
	class ConceptClass;
	class DataClass;
	struct DataClassInfo;
	class Struct;

	// Exposition
	/*
	template <typename T>
	struct SymbolicTraits
	{
		static Type GetType();

		// For Custom Data Classes
		static Object GetCanonicalFieldValue(const T& obj, Symbol field);
		static T InstanceFromCanonical(Symbol field, Object value);

		// For Generated Custom Data Classes
		static std::vector<Symbol> GetCanonicalFields();

		// For Custom Opaque Classes
		static std::shared_ptr<Opaque> GetOpaque(T obj);
		static T InstanceFromOpaque(std::shared_ptr<decltype(GetOpaque(std::declval<T>()))> opaque);
	}
	*/

	// Exposition
	/*
	template <Type() GetSymbolicType>
	struct SymbolicTypeImportTraits
	{
	};
	*/
	template <auto GetSymbolicType>
	struct SymbolicTypeImportTraits
	{
		inline static auto GetType()
		{
			return std::invoke(GetSymbolicType);
		}
	};

	template <typename T, typename Enabled = void>
	struct IsSymbolicTypeImportTraits_t : std::false_type
	{
	};

	template <auto GetSymbolicType>
	struct IsSymbolicTypeImportTraits_t<SymbolicTypeImportTraits<GetSymbolicType>> : std::true_type
	{
	};

	// Exposition
	/*
	template <Symbol() GetSymbol>
	struct SymbolicTypeExportTraits
	{
	};
	*/
	template <auto GetSymbolicSymbol>
	struct SymbolicTypeExportTraits
	{
		inline static auto GetSymbol()
		{
			return std::invoke(GetSymbolicSymbol);
		}
	};

	template <typename T, typename Enabled = void>
	struct IsSymbolicTypeExportTraits_t : std::false_type
	{
	};

	template <auto GetSymbolicSymbol>
	struct IsSymbolicTypeExportTraits_t<SymbolicTypeExportTraits<GetSymbolicSymbol>> : std::true_type
	{
	};

	// Exposition
	/*
	template <typename... DirectBases>
	struct SymbolicTypeDirectBasesTraits
	{
	};
	*/
	template <typename... DirectBases>
	struct SymbolicTypeDirectBasesTraits
	{
	};

	template <typename T, typename Enabled = void>
	struct IsSymbolicTypeDirectBasesTraits_t : std::false_type
	{
		using DirectBasesTuple = std::tuple<>;
		using DirectConceptBasesTuple = std::tuple<>;
	};

	template <typename... DirectBases>
	struct IsSymbolicTypeDirectBasesTraits_t<SymbolicTypeDirectBasesTraits<DirectBases...>> : std::true_type
	{
		using DirectBasesTuple = std::tuple<DirectBases...>;

		using DirectConceptBasesTuple =
			decltype(std::tuple_cat
			(
				std::declval
				<
					std::conditional_t
					<
						std::is_convertible_v<decltype(SymbolicTraits<DirectBases>::GetType()), ConceptClass>, std::tuple<DirectBases>, std::tuple<>
					>
				>()...
			));
	};

	// Exposition
	/*
	template <Symbol() Symbol, U(T) GetValue, T(U) InstanceFrom = [](U fieldValue) { return T(std::move(fieldValue)); }>
	struct SymbolicCanonicalFieldTraits
	{
	};
	*/
	template <auto GetSymbol, auto GetValue, auto InstanceFrom = nullptr>
	struct SymbolicCanonicalFieldTraits
	{
		template <typename T>
		using Type = std::decay_t<decltype(std::invoke(GetValue, std::declval<const T&>()))>;

		static Symbol GetCanonicalField();

		template <typename T>
		static Object GetCanonicalFieldValue(const T& container);

		template <typename T>
		static T InstanceFromCanonical(Object value);
	};

	template <typename T, typename Enabled = void>
	struct IsSymbolicCanonicalFieldTraits_t : std::false_type
	{
	};

	template <auto GetSymbol, auto GetValue, auto InstanceFrom>
	struct IsSymbolicCanonicalFieldTraits_t<SymbolicCanonicalFieldTraits<GetSymbol, GetValue, InstanceFrom>> : std::true_type
	{
	};

	// Exposition
	/*
	template <Symbol() Symbol, U(T) GetValue>
	struct SymbolicCanonicalStructFieldTraits
	{
	};
	*/
	template <auto GetSymbol, auto GetValue>
	struct SymbolicCanonicalStructFieldTraits
	{
		template <typename T>
		using Type = std::decay_t<decltype(std::invoke(GetValue, std::declval<const T&>()))>;

		static Symbol GetCanonicalStructField();

		template <typename T>
		static Type<T> GetCanonicalStructFieldValue(const T& container);

		template <typename T>
		static Type<T> GetCanonicalStructFieldValueFromStruct(Struct& struct_);
	};

	template <typename T, typename Enabled = void>
	struct IsSymbolicCanonicalStructFieldTraits : std::false_type
	{
		template <typename C>
		using ArgTupleResult = std::tuple<>;
	};

	template <auto GetSymbol, auto GetValue>
	struct IsSymbolicCanonicalStructFieldTraits<SymbolicCanonicalStructFieldTraits<GetSymbol, GetValue>> : std::true_type
	{
		template <typename C>
		using ArgTupleResult = std::tuple<typename SymbolicCanonicalStructFieldTraits<GetSymbol, GetValue>::template Type<C>>;
	};

	template <typename T, typename... Attributes>
	class GeneratedDataClassSymbolicTraits
	{
		private:
			static std::optional<DataClass> TryGetType();

			template <typename Attr0, typename... AttrR>
			static std::optional<DataClass> TryGetType();

			template <typename Attr0, typename... AttrR>
			static std::optional<Symbol> TryGetSymbol();

			template <typename... Bases>
			static std::set<ConceptClass> GetDirectConceptBases(const std::tuple<Bases...>* nullpointer);

			static std::optional<Object> TryGetCanonicalFieldValueImpl(const T& obj, Symbol field);

			template <typename Attr0, typename... AttrR>
			static std::optional<Object> TryGetCanonicalFieldValueImpl(const T& obj, Symbol field);

			static std::optional<T> TryInstanceFromCanonical(const Symbol& field, Object& obj);

			template <typename Attr0, typename... AttrR>
			static std::optional<T> TryInstanceFromCanonical(const Symbol& field, Object& obj);

			static void BuildCanonicalStructValueImpl(const T& obj, std::map<Symbol, Object>& structMemberOverrides);

			template <typename Attr0, typename... AttrR>
			static void BuildCanonicalStructValueImpl(const T& obj, std::map<Symbol, Object>& structMemberOverrides);

			template <typename Attr>
			static auto GetCanonicalStructArgTupleImpl(Struct& struct_) -> typename IsSymbolicCanonicalStructFieldTraits<Attr>::template ArgTupleResult<T>;

			static constexpr bool ConstructableFromCanonicalStruct();
			static std::optional<T> TryInstanceFromCanonicalStruct(Struct value);

			template <typename Attr>
			static std::optional<Symbol> GetCanonicalFieldImpl();
		public:
			using DirectBases = decltype(std::tuple_cat(std::declval<typename IsSymbolicTypeDirectBasesTraits_t<Attributes>::DirectBasesTuple>()...));
			using DirectConceptBases = decltype(std::tuple_cat(std::declval<typename IsSymbolicTypeDirectBasesTraits_t<Attributes>::DirectConceptBasesTuple>()...));

			static DataClass GetType();
			static Symbol GetSymbol();
			static DataClassInfo GetInfo();
			static Object GetCanonicalFieldValue(const T& obj, Symbol field);
			static T InstanceFromCanonical(const Symbol& field, Object value);
			static std::vector<Symbol> GetCanonicalFields();
	};
}

#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/Standard/Structures.hpp"

namespace Kros::Core
{
	template <auto GetSymbol, auto GetValue, auto InstanceFrom>
	inline Symbol SymbolicCanonicalFieldTraits<GetSymbol, GetValue, InstanceFrom>::GetCanonicalField()
	{
		static Symbol canonicalField = std::invoke(GetSymbol);
		return canonicalField;
	}

	template <auto GetSymbol, auto GetValue, auto InstanceFrom>
	template <typename T>
	inline Object SymbolicCanonicalFieldTraits<GetSymbol, GetValue, InstanceFrom>::GetCanonicalFieldValue(const T& container)
	{
		return std::invoke(GetValue, container);
	}

	template <auto GetSymbol, auto GetValue>
	inline Symbol SymbolicCanonicalStructFieldTraits<GetSymbol, GetValue>::GetCanonicalStructField()
	{
		static Symbol canonicalStructField = std::invoke(GetSymbol);
		return canonicalStructField;
	}

	template <auto GetSymbol, auto GetValue>
	template <typename T>
	inline typename SymbolicCanonicalStructFieldTraits<GetSymbol, GetValue>::template Type<T> SymbolicCanonicalStructFieldTraits<GetSymbol, GetValue>::GetCanonicalStructFieldValue(const T& container)
	{
		return std::invoke(GetValue, container);
	}

	template <auto GetSymbol, auto GetValue>
	template <typename T>
	inline typename SymbolicCanonicalStructFieldTraits<GetSymbol, GetValue>::template Type<T> SymbolicCanonicalStructFieldTraits<GetSymbol, GetValue>::GetCanonicalStructFieldValueFromStruct(Struct& struct_)
	{
		return object_cast<Type<T>>(struct_.GetMemberOverrides().at(GetCanonicalStructField()));
	}

	template <auto GetSymbol, auto GetValue, auto InstanceFrom>
	template <typename T>
	inline T SymbolicCanonicalFieldTraits<GetSymbol, GetValue, InstanceFrom>::InstanceFromCanonical(Object value)
	{
		if constexpr (InstanceFrom == nullptr)
			return T { object_cast<Type<T>>(std::move(value)) };
		else
			return std::invoke(InstanceFrom, std::move(value));
	}

	template <typename T, typename... Attributes>
	inline std::optional<DataClass> GeneratedDataClassSymbolicTraits<T, Attributes...>::TryGetType()
	{
		return std::nullopt;
	}

	template <typename T, typename... Attributes>
	template <typename Attr0, typename... AttrR>
	inline std::optional<DataClass> GeneratedDataClassSymbolicTraits<T, Attributes...>::TryGetType()
	{
		if constexpr (IsSymbolicTypeImportTraits_t<Attr0>::value)
			return Attr0::GetType();

		if constexpr (sizeof...(AttrR) > 0)
			return TryGetType<AttrR...>();
		else
			return TryGetType();
	}

	template <typename T, typename... Attributes>
	template <typename Attr0, typename... AttrR>
	inline std::optional<Symbol> GeneratedDataClassSymbolicTraits<T, Attributes...>::TryGetSymbol()
	{
		if constexpr (IsSymbolicTypeExportTraits_t<Attr0>::value)
			return Attr0::GetSymbol();

		if constexpr (sizeof...(AttrR) > 0)
			return TryGetSymbol<AttrR...>();
		else
			return std::nullopt;
	}

	template <typename T, typename... Attributes>
	inline std::optional<Object> GeneratedDataClassSymbolicTraits<T, Attributes...>::TryGetCanonicalFieldValueImpl(const T& obj, Symbol field)
	{
		return std::nullopt;
	}

	template <typename T, typename... Attributes>
	template <typename Attr0, typename... AttrR>
	inline std::optional<Object> GeneratedDataClassSymbolicTraits<T, Attributes...>::TryGetCanonicalFieldValueImpl(const T& obj, Symbol field)
	{
		if constexpr (IsSymbolicCanonicalFieldTraits_t<Attr0>::value)
		{
			if (Attr0::GetCanonicalField() == field)
				return Attr0::GetCanonicalFieldValue(obj);
		}

		if constexpr (sizeof...(AttrR) > 0)
			return TryGetCanonicalFieldValueImpl<AttrR...>(obj, std::move(field));
		else
			return TryGetCanonicalFieldValueImpl(obj, std::move(field));
	}

	template <typename T, typename... Attributes>
	inline std::optional<T> GeneratedDataClassSymbolicTraits<T, Attributes...>::TryInstanceFromCanonical(const Symbol& field, Object& obj)
	{
		return std::nullopt;
	}

	template <typename T, typename... Attributes>
	template <typename Attr0, typename... AttrR>
	inline std::optional<T> GeneratedDataClassSymbolicTraits<T, Attributes...>::TryInstanceFromCanonical(const Symbol& field, Object& obj)
	{
		if constexpr (IsSymbolicCanonicalFieldTraits_t<Attr0>::value)
		{
			if (Attr0::GetCanonicalField() == field)
				return Attr0::template InstanceFromCanonical<T>(std::move(obj));
		}

		if constexpr (sizeof...(AttrR) > 0)
			return TryInstanceFromCanonical<AttrR...>(field, obj);
		else
			return TryInstanceFromCanonical(field, obj);
	}
	
	template <typename T, typename... Attributes>
	inline void GeneratedDataClassSymbolicTraits<T, Attributes...>::BuildCanonicalStructValueImpl(const T& obj, std::map<Symbol, Object>& structMemberOverrides)
	{
	}

	template <typename T, typename... Attributes>
	template <typename Attr0, typename... AttrR>
	inline void GeneratedDataClassSymbolicTraits<T, Attributes...>::BuildCanonicalStructValueImpl(const T& obj, std::map<Symbol, Object>& structMemberOverrides)
	{
		if constexpr (IsSymbolicCanonicalStructFieldTraits<Attr0>::value)
			structMemberOverrides.emplace(Attr0::GetCanonicalStructField(), Attr0::GetCanonicalStructFieldValue(obj));

		if constexpr (sizeof...(AttrR) > 0)
			return BuildCanonicalStructValueImpl<AttrR...>(obj, structMemberOverrides);
		else
			return BuildCanonicalStructValueImpl(obj, structMemberOverrides);
	}

	template <typename T, typename... Attributes>
	template <typename Attr>
	inline auto GeneratedDataClassSymbolicTraits<T, Attributes...>::GetCanonicalStructArgTupleImpl(Struct& struct_) -> typename IsSymbolicCanonicalStructFieldTraits<Attr>::template ArgTupleResult<T>
	{
		if constexpr (IsSymbolicCanonicalStructFieldTraits<Attr>::value)
			return std::make_tuple(Attr::template GetCanonicalStructFieldValueFromStruct<T>(struct_));
		else
			return std::tuple<>();
	}

	namespace detail
	{
		template <typename T, typename ArgsTuple>
		struct is_makeable_from_tuple : std::false_type
		{
		};

		template <typename T, typename... Args>
		struct is_makeable_from_tuple<T, std::tuple<Args...>> : std::is_constructible<T, Args...>
		{
		};

		template <typename T, typename ArgsTuple>
		inline const bool is_makeable_from_tuple_v = is_makeable_from_tuple<T, ArgsTuple>::value;
	}

	template <typename T, typename... Attributes>
	inline constexpr bool GeneratedDataClassSymbolicTraits<T, Attributes...>::ConstructableFromCanonicalStruct()
	{
		return detail::is_makeable_from_tuple_v<T, decltype(std::tuple_cat(GetCanonicalStructArgTupleImpl<Attributes>(std::declval<Struct&>())...))>;
	}

	template <typename T, typename... Attributes>
	inline std::optional<T> GeneratedDataClassSymbolicTraits<T, Attributes...>::TryInstanceFromCanonicalStruct(Struct value)
	{
		if constexpr (ConstructableFromCanonicalStruct())
			return std::make_from_tuple<T>(std::tuple_cat(GetCanonicalStructArgTupleImpl<Attributes>(value)...));
		else
			return std::nullopt;
	}

	template <typename T, typename... Attributes>
	template <typename Attr>
	inline std::optional<Symbol> GeneratedDataClassSymbolicTraits<T, Attributes...>::GetCanonicalFieldImpl()
	{
		if constexpr (IsSymbolicCanonicalStructFieldTraits<Attr>::value)
			return Standard::Struct::symbol();
		else if constexpr (IsSymbolicCanonicalFieldTraits_t<Attr>::value)
			return Attr::GetCanonicalField();
		else
			return std::nullopt;
	}

	template <typename T, typename... Attributes>
	inline DataClass GeneratedDataClassSymbolicTraits<T, Attributes...>::GetType()
	{
		if constexpr ((IsSymbolicTypeImportTraits_t<Attributes>::value || ...))
			return TryGetType<Attributes...>().value();
		else
			return T::symbolic_type();
	}

	template <typename T, typename... Attributes>
	inline Symbol GeneratedDataClassSymbolicTraits<T, Attributes...>::GetSymbol()
	{
		if constexpr ((IsSymbolicTypeExportTraits_t<Attributes>::value || ...))
			return TryGetSymbol<Attributes...>().value();
		else
			return T::symbol();
	}

	template <typename T, typename... Attributes>
	template <typename... Bases>
	inline std::set<ConceptClass> GeneratedDataClassSymbolicTraits<T, Attributes...>::GetDirectConceptBases(const std::tuple<Bases...>* nullpointer)
	{
		return { SymbolicTraits<Bases>::GetType()... };
	}

	template <typename T, typename... Attributes>
	inline DataClassInfo GeneratedDataClassSymbolicTraits<T, Attributes...>::GetInfo()
	{
		auto&& directConceptBases = GetDirectConceptBases((const DirectConceptBases *)(nullptr));
		auto&& canonicalFields = GetCanonicalFields();
		return DataClassInfo { .DirectConceptBases=std::move(directConceptBases), .CanonicalFields=std::unordered_set<Symbol>(std::make_move_iterator(canonicalFields.begin()), std::make_move_iterator(canonicalFields.end())) };
	}

	template <typename T, typename... Attributes>
	inline Object GeneratedDataClassSymbolicTraits<T, Attributes...>::GetCanonicalFieldValue(const T& obj, Symbol field)
	{
		if (auto canonicalFieldValue = TryGetCanonicalFieldValueImpl<Attributes...>(obj, std::move(field)))
			return *canonicalFieldValue;
		else
		{
			if (field == Standard::Struct::symbol())
			{
				std::map<Symbol, Object> structMemberOverrides;

				BuildCanonicalStructValueImpl<Attributes...>(obj, structMemberOverrides);

				if (structMemberOverrides.size())
					return Struct(std::move(structMemberOverrides));
			}

			throw std::invalid_argument("Not a Canonical Field.");
		}
	}

	template <typename T, typename... Attributes>
	inline T GeneratedDataClassSymbolicTraits<T, Attributes...>::InstanceFromCanonical(const Symbol& field, Object value)
	{
		if (auto result = TryInstanceFromCanonical<Attributes...>(field, value))
			return *result;
		else
		{
			if (field == Standard::Struct::symbol())
			{
				if (auto resultFromStruct = TryInstanceFromCanonicalStruct(object_cast<Struct>(std::move(value))))
					return *resultFromStruct;
			}

			throw std::invalid_argument("Not a Canonical Field.");
		}
	}

	template <typename T, typename... Attributes>
	inline std::vector<Symbol> GeneratedDataClassSymbolicTraits<T, Attributes...>::GetCanonicalFields()
	{
		std::set<Symbol> canonicalFieldsSet;

		for (auto canonicalField : { GetCanonicalFieldImpl<Attributes>()... })
		{
			if (canonicalField)
				canonicalFieldsSet.insert(std::move(*canonicalField));
		}

		return std::vector<Symbol>(std::make_move_iterator(canonicalFieldsSet.begin()), std::make_move_iterator(canonicalFieldsSet.end()));
	}
}

#endif
