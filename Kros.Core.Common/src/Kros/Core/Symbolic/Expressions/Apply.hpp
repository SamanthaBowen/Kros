#ifndef Kros_Core_Symbolic_Expressions_Apply_hpp
#define Kros_Core_Symbolic_Expressions_Apply_hpp

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "Kros/Core/Symbolic/detail/SymbolicTraits/GeneratedDataClass.hpp"

namespace Kros::Core
{
	struct Expression;
	class FiatDataClass;
}

namespace Kros::Core::Expressions
{
	struct Apply
	{
		static FiatDataClass symbolic_type();

		Utils::value_ptr<Expression> Function;
		Utils::value_ptr<Expression> Argument;

		bool operator ==(const Apply& rhs) const;
		bool operator !=(const Apply& rhs) const;

		size_t hash_code() const;
		std::string to_string() const;
	};

	inline bool Apply::operator ==(const Apply& rhs) const
	{
		return
			(Function == rhs.Function) and
			(Argument == rhs.Argument);
	}

	inline bool Apply::operator !=(const Apply& rhs) const
	{
		return !(*this == rhs);
	}
};

#include "Kros/Core/Symbolic/Standard/Reflection.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Expressions::Apply> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::Apply,
			SymbolicTypeExportTraits<&Standard::Apply::symbol>,
			SymbolicCanonicalStructFieldTraits<Standard::Apply::Function::symbol, &Expressions::Apply::Function>,
			SymbolicCanonicalStructFieldTraits<Standard::Apply::Argument::symbol, &Expressions::Apply::Argument>
		>
	{
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::Expressions::Apply>
	{
		inline size_t operator ()(const Kros::Core::Expressions::Apply& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Expression.hpp"

namespace Kros::Core::Expressions
{
	inline size_t Apply::hash_code() const
	{
		return Utils::combined_hash(Function, Argument);
	}
}

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

#endif
