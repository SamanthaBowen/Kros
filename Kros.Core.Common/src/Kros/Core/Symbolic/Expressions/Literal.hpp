#ifndef Kros_Core_Symbolic_Expressions_Literal_hpp
#define Kros_Core_Symbolic_Expressions_Literal_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/detail/SymbolicTraits/GeneratedDataClass.hpp"

namespace Kros::Core
{
	class FiatDataClass;
}

namespace Kros::Core::Expressions
{
	struct Literal
	{
		static FiatDataClass symbolic_type();

		Object Value;

		bool operator ==(const Literal& rhs) const;
		bool operator !=(const Literal& rhs) const;

		size_t hash_code() const;
		std::string to_string() const;
	};

	inline bool Literal::operator ==(const Literal& rhs) const
	{
		return Value == rhs.Value;
	}

	inline bool Literal::operator !=(const Literal& rhs) const
	{
		return Value != rhs.Value;
	}

	inline size_t Literal::hash_code() const
	{
		return std::hash<Object>()(Value);
	}
}

#include "Kros/Core/Symbolic/Standard/Reflection.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Expressions::Literal> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::Literal,
			SymbolicTypeExportTraits<&Standard::Literal::symbol>,
			SymbolicCanonicalFieldTraits<Standard::Literal::Value::symbol, &Expressions::Literal::Value>
		>
	{
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::Expressions::Literal>
	{
		inline size_t operator ()(const Kros::Core::Expressions::Literal& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

#endif
