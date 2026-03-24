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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueProc_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueProc_hpp

#include <functional>
#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/Core/Symbolic/FiatDataClass.hpp"
#include "Kros/Core/Symbolic/Object.hpp"
#include "detail/OpaqueProcFunc.hpp"

namespace Kros::Core
{
	struct OpaqueProc
	{
		public:
			using direct_bases = std::tuple<>;
			static FiatDataClass symbolic_type();

			OpaqueProcFunc Function;
			Object Argument;

			OpaqueProc(OpaqueProcFunc function, Object argument);
			explicit OpaqueProc(const Struct& other);

			explicit operator Struct() const;

			bool operator ==(const OpaqueProc& rhs) const;
			bool operator !=(const OpaqueProc& rhs) const;

			Object operator ()() const;

			size_t hash_code() const;
			std::string to_string() const;

			Object Invoke() const;
	};

	inline OpaqueProc OpaqueProcFunc::Apply(Object argument) const
	{
		return OpaqueProc { *this, std::move(argument) };
	}

	inline OpaqueProc::OpaqueProc(OpaqueProcFunc function, Object argument) :
		Function(std::move(function)),
		Argument(std::move(argument))
	{
	}

	inline bool OpaqueProc::operator ==(const OpaqueProc& rhs) const
	{
		return
			(Function == rhs.Function) and
			(Argument == rhs.Argument);
	}

	inline bool OpaqueProc::operator !=(const OpaqueProc& rhs) const
	{
		return !(*this == rhs);
	}

	inline Object OpaqueProc::operator ()() const
	{
		return Invoke();
	}

	inline size_t OpaqueProc::hash_code() const
	{
		return Utils::combined_hash(Function, Argument);
	}

	inline Object OpaqueProc::Invoke() const
	{
		return Function.ApplyAndInvoke(Argument);
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueProc>
	{
		inline size_t operator ()(const Kros::Core::OpaqueProc& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
