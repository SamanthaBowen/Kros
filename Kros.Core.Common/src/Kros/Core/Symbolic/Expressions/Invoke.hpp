#ifndef Kros_Core_Symbolic_Expressions_Invoke_hpp
#define Kros_Core_Symbolic_Expressions_Invoke_hpp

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
	struct Invoke
	{
		static FiatDataClass symbolic_type();

		Utils::value_ptr<Expression> Procedure;

		bool operator ==(const Invoke& rhs) const;
		bool operator !=(const Invoke& rhs) const;

		size_t hash_code() const;
		std::string to_string() const;
	};

	inline bool Invoke::operator ==(const Invoke& rhs) const
	{
		return Procedure == rhs.Procedure;
	}

	inline bool Invoke::operator !=(const Invoke& rhs) const
	{
		return Procedure != rhs.Procedure;
	}
};

#include "Kros/Core/Symbolic/Standard/Reflection.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Expressions::Invoke> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::Invoke,
			SymbolicTypeExportTraits<&Standard::Invoke::symbol>,
			SymbolicCanonicalFieldTraits<Standard::Invoke::Procedure::symbol, &Expressions::Invoke::Procedure>
		>
	{
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::Expressions::Invoke>
	{
		inline size_t operator ()(const Kros::Core::Expressions::Invoke& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Expression.hpp"

namespace Kros::Core::Expressions
{
	inline size_t Invoke::hash_code() const
	{
		return Utils::combined_hash(Procedure);
	}
}

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

#endif
