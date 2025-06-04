#ifndef Kros_Core_Symbolic_Expressions_ComposeStruct_hpp
#define Kros_Core_Symbolic_Expressions_ComposeStruct_hpp

#include <map>

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "Kros/Core/Symbolic/Symbol.hpp"
#include "Kros/Core/Symbolic/detail/SymbolicTraits/GeneratedDataClass.hpp"

namespace Kros::Core
{
	struct Expression;
	class FiatDataClass;
}

namespace Kros::Core::Expressions
{
	// TODO: Separate this from the other "basic" Expression into a new category of "shortcut" or "simplified" Expressions.
	struct ComposeStruct
	{
		static FiatDataClass symbolic_type();

		std::map<Symbol, Utils::value_ptr<Expression>> MemberOverrides;

		bool operator ==(const ComposeStruct& rhs) const;
		bool operator !=(const ComposeStruct& rhs) const;

		size_t hash_code() const;
		std::string to_string() const;
	};

	inline bool ComposeStruct::operator ==(const ComposeStruct& rhs) const
	{
		return MemberOverrides == rhs.MemberOverrides;
	}

	inline bool ComposeStruct::operator !=(const ComposeStruct& rhs) const
	{
		return !(*this == rhs);
	}
};

#include "Kros/Core/Symbolic/Standard/Reflection.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Expressions::ComposeStruct> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::ComposeStruct,
			SymbolicTypeExportTraits<&Standard::ComposeStruct::symbol>,
			SymbolicCanonicalFieldTraits<Standard::ComposeStruct::MemberOverrides::symbol, &Expressions::ComposeStruct::MemberOverrides>
		>
	{
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::Expressions::ComposeStruct>
	{
		inline size_t operator ()(const Kros::Core::Expressions::ComposeStruct& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Expression.hpp"

namespace Kros::Core::Expressions
{
	inline size_t ComposeStruct::hash_code() const
	{
		return Utils::collection_hash(MemberOverrides);
	}
}

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

#endif
