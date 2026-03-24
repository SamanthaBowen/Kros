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

#ifndef Kros_Core_Symbolic_Expressions_ComposeStruct_hpp
#define Kros_Core_Symbolic_Expressions_ComposeStruct_hpp

#include <map>

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

#include "Kros/Core/Symbolic/Symbol.hpp"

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

#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

#endif
