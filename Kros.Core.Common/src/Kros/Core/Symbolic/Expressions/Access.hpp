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

#ifndef Kros_Core_Symbolic_Expressions_Access_hpp
#define Kros_Core_Symbolic_Expressions_Access_hpp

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
	struct Access
	{
		static FiatDataClass symbolic_type();

		Utils::value_ptr<Expression> Container;
		Symbol Field;

		bool operator ==(const Access& rhs) const;
		bool operator !=(const Access& rhs) const;

		size_t hash_code() const;
		std::string to_string() const;
	};

	inline bool Access::operator ==(const Access& rhs) const
	{
		return
			(Container == rhs.Container) and
			(Field == rhs.Field);
	}

	inline bool Access::operator !=(const Access& rhs) const
	{
		return !(*this == rhs);
	}
};

namespace std
{
	template <>
	struct hash<Kros::Core::Expressions::Access>
	{
		inline size_t operator ()(const Kros::Core::Expressions::Access& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/Expression.hpp"

namespace Kros::Core::Expressions
{
	inline size_t Access::hash_code() const
	{
		return Utils::combined_hash(Container, Field);
	}
}

#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

#endif
