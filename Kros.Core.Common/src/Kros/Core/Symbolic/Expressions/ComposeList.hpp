#ifndef Kros_Core_Symbolic_Expressions_ComposeList_hpp
#define Kros_Core_Symbolic_Expressions_ComposeList_hpp

#include <vector>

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
	// TODO: Separate this from the other "basic" Expression into a new category of "shortcut" or "simplified" Expressions.
	struct ComposeList
	{
		static FiatDataClass symbolic_type();

		std::vector<Utils::value_ptr<Expression>> Items;

		bool operator ==(const ComposeList& rhs) const;
		bool operator !=(const ComposeList& rhs) const;

		size_t hash_code() const;
		std::string to_string() const;
	};

	inline bool ComposeList::operator ==(const ComposeList& rhs) const
	{
		return Items == rhs.Items;
	}

	inline bool ComposeList::operator !=(const ComposeList& rhs) const
	{
		return !(*this == rhs);
	}
};

#include "Kros/Core/Symbolic/Standard/Reflection.hpp"

namespace Kros::Core
{
	template <>
	struct SymbolicTraits<Expressions::ComposeList> :
		GeneratedDataClassSymbolicTraits
		<
			Expressions::ComposeList,
			SymbolicTypeExportTraits<&Standard::ComposeList::symbol>,
			SymbolicCanonicalFieldTraits<Standard::ComposeList::Items::symbol, &Expressions::ComposeList::Items>
		>
	{
	};
}

namespace std
{
	template <>
	struct hash<Kros::Core::Expressions::ComposeList>
	{
		inline size_t operator ()(const Kros::Core::Expressions::ComposeList& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Expression.hpp"

namespace Kros::Core::Expressions
{
	inline size_t ComposeList::hash_code() const
	{
		return Utils::collection_hash(Items);
	}
}

#include "Kros/Core/Symbolic/FiatDataClass.hpp"

#endif
