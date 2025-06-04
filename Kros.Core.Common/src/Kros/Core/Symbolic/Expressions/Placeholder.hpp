#ifndef Kros_Core_Symbolic_Expressions_Placeholder_hpp
#define Kros_Core_Symbolic_Expressions_Placeholder_hpp

#include <variant>
#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/SymbolicTraits/GeneratedDataClass.hpp"

namespace Kros::Core
{
	class FiatDataClass;
}

namespace Kros::Core::Expressions
{
	struct Placeholder
	{
		static FiatDataClass symbolic_type();

		std::variant<uint64_t, Symbol> Identifier;

		Placeholder(std::variant<uint64_t, Symbol> identifier);
		Placeholder(uint64_t identifier);
		Placeholder(Symbol identifier);

		bool operator ==(const Placeholder& rhs) const;
		bool operator !=(const Placeholder& rhs) const;

		size_t hash_code() const;
		std::string to_string() const;
	};

	inline Placeholder::Placeholder(std::variant<uint64_t, Symbol> identifier) :
		Identifier(std::move(identifier))
	{
	}

	inline Placeholder::Placeholder(uint64_t identifier) :
		Identifier(std::move(identifier))
	{
	}

	inline Placeholder::Placeholder(Symbol identifier) :
		Identifier(std::move(identifier))
	{
	}

	inline bool Placeholder::operator ==(const Placeholder& rhs) const
	{
		return Identifier == rhs.Identifier;
	}

	inline bool Placeholder::operator !=(const Placeholder& rhs) const
	{
		return Identifier != rhs.Identifier;
	}

	inline size_t Placeholder::hash_code() const
	{
		return std::hash<std::variant<uint64_t, Symbol>>()(Identifier);
	}
};

#include "Kros/Core/Symbolic/Standard/Reflection.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Expressions::Placeholder> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::Placeholder,
			SymbolicTypeExportTraits<&Standard::Placeholder::symbol>,
			SymbolicCanonicalFieldTraits<&Standard::Placeholder::Identifier::symbol, &Expressions::Placeholder::Identifier>
		>
	{
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::Expressions::Placeholder>
	{
		inline size_t operator ()(const Kros::Core::Expressions::Placeholder& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

#endif
