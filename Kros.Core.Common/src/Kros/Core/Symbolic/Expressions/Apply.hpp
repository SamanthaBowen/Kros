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

#ifndef Kros_Core_Symbolic_Expressions_Apply_hpp
#define Kros_Core_Symbolic_Expressions_Apply_hpp

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Utils/Pointers/value_ptr.hpp>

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

#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

#endif
