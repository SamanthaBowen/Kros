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

#ifndef Kros_Core_Symbolic_Expressions_ComposeList_hpp
#define Kros_Core_Symbolic_Expressions_ComposeList_hpp

#include <vector>

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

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

#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

#endif
