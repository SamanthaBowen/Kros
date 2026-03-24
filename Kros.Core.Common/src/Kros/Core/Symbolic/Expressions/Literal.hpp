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

#ifndef Kros_Core_Symbolic_Expressions_Literal_hpp
#define Kros_Core_Symbolic_Expressions_Literal_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/Core/Symbolic/detail/Object.hpp"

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

#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

#endif
