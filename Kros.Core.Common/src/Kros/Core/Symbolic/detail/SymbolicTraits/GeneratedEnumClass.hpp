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

#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_GeneratedEnumClass_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_GeneratedEnumClass_hpp

#include "GeneratedDataClass.hpp"

#include "Kros/Core/Symbolic/Standard/Enums.hpp"

namespace Kros::Core
{
	class Object;
	class DataClass;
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
	template <T Value, Symbol() GetSymbol>
	struct SymbolicEnumValueTraits
	{
	};
	*/
	template <auto Value, auto GetSymbol, bool IsCanonical>
	struct SymbolicEnumValueTraits
	{
		using ValueType = decltype(Value);

		static std::optional<Symbol> TryGetCanonicalFieldValue(ValueType enumValue);
		static std::optional<ValueType> TryInstanceFromCanonical(const Symbol& symbol);
	};

	struct SymbolicEnumSymbolCanonicalFieldTraits
	{
	};

	namespace detail
	{
		template <typename T, typename Enabled = void>
		struct IsSymbolicEnumValueTraits_t : std::false_type
		{
		};

		template <auto Value, auto GetSymbol, bool IsCanonical>
		struct IsSymbolicEnumValueTraits_t<SymbolicEnumValueTraits<Value, GetSymbol, IsCanonical>> : std::true_type
		{
		};

		template <typename T, typename EnumAttribute, typename... OtherAttributes>
		struct SymbolicEnumAttributeAsDataAttribute
		{
			using type = EnumAttribute;
		};

		template <typename T, auto Value, auto GetSymbol, bool IsCanonical, typename... OtherAttributes>
		struct SymbolicEnumAttributeAsDataAttribute<T, SymbolicEnumValueTraits<Value, GetSymbol, IsCanonical>, OtherAttributes...>
		{
			using type = void;
		};

		template <typename T, typename... OtherAttributes>
		struct SymbolicEnumAttributeAsDataAttribute<T, SymbolicEnumSymbolCanonicalFieldTraits, OtherAttributes...>
		{
			public:
				static Symbol GetCanonicalFieldValue(T enumValue);
				static T InstanceFromCanonical(const Symbol& symbol);
				static T InstanceFromCanonicalObject(const Object& symbol);

				using type = SymbolicCanonicalFieldTraits<Standard::EnumValue::Symbol::symbol, GetCanonicalFieldValue, InstanceFromCanonicalObject>;
		};

		template <typename T, typename EnumAttribute, typename... OtherAttributes>
		using SymbolicEnumAttributeAsDataAttribute_t = SymbolicEnumAttributeAsDataAttribute<T, EnumAttribute, OtherAttributes...>::type;
	}

	template <typename T, typename... Attributes>
	class GeneratedEnumClassSymbolicTraits :
		public GeneratedDataClassSymbolicTraits<T, detail::SymbolicEnumAttributeAsDataAttribute_t<T, Attributes, Attributes...>...>
	{
	};
}

namespace Kros::Core
{
	template <auto Value, auto GetSymbol, bool IsCanonical>
	inline std::optional<Symbol> SymbolicEnumValueTraits<Value, GetSymbol, IsCanonical>::TryGetCanonicalFieldValue(ValueType enumValue)
	{
		if (IsCanonical and (Value == enumValue))
			return std::invoke(GetSymbol);
		else
			return std::nullopt;
	}

	template <auto Value, auto GetSymbol, bool IsCanonical>
	inline std::optional<decltype(Value)> SymbolicEnumValueTraits<Value, GetSymbol, IsCanonical>::TryInstanceFromCanonical(const Symbol& symbol)
	{
		if (std::invoke(GetSymbol) == symbol)
			return Value;
		else
			return std::nullopt;
	}

	namespace detail
	{
		template <typename T, typename... Attributes>
		struct SymbolicEnumValueTraitsAggregate;

		template <typename T>
		struct SymbolicEnumValueTraitsAggregate<T>
		{
			public:
				inline static Symbol GetCanonicalFieldValue(T enumValue)
				{
					throw std::invalid_argument("Enum Value does not have an associated Canonical Symbol.");
				}

				inline static T InstanceFromCanonical(const Symbol& symbol)
				{
					throw std::invalid_argument("Enum does not have a value associated with given Symbol.");
				}
		};

		template <typename T, typename Attr0, typename... AttrRest>
		struct SymbolicEnumValueTraitsAggregate<T, Attr0, AttrRest...>
		{
			public:
				static Symbol GetCanonicalFieldValue(T enumValue)
				{
					if constexpr (IsSymbolicEnumValueTraits_t<Attr0>::value)
					{
						if (auto symbol = Attr0::TryGetCanonicalFieldValue(enumValue))
							return *symbol;
					}

					return SymbolicEnumValueTraitsAggregate<T, AttrRest...>::GetCanonicalFieldValue(enumValue);
				}

				static T InstanceFromCanonical(const Symbol& symbol)
				{
					if constexpr (IsSymbolicEnumValueTraits_t<Attr0>::value)
					{
						if (auto enumValue = Attr0::TryInstanceFromCanonical(symbol))
							return *enumValue;
					}

					return SymbolicEnumValueTraitsAggregate<T, AttrRest...>::InstanceFromCanonical(symbol);
				}
		};
	}

	template <typename T, typename... OtherAttributes>
	inline Symbol detail::SymbolicEnumAttributeAsDataAttribute<T, SymbolicEnumSymbolCanonicalFieldTraits, OtherAttributes...>::GetCanonicalFieldValue(T enumValue)
	{
		return detail::SymbolicEnumValueTraitsAggregate<T, OtherAttributes...>::GetCanonicalFieldValue(enumValue);
	}

	template <typename T, typename... OtherAttributes>
	inline T detail::SymbolicEnumAttributeAsDataAttribute<T, SymbolicEnumSymbolCanonicalFieldTraits, OtherAttributes...>::InstanceFromCanonical(const Symbol& symbol)
	{
		return detail::SymbolicEnumValueTraitsAggregate<T, OtherAttributes...>::InstanceFromCanonical(symbol);
	}

	template <typename T, typename... OtherAttributes>
	inline T detail::SymbolicEnumAttributeAsDataAttribute<T, SymbolicEnumSymbolCanonicalFieldTraits, OtherAttributes...>::InstanceFromCanonicalObject(const Object& symbol)
	{
		return InstanceFromCanonical(object_cast<Symbol>(symbol));
	}
}

#endif
