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

#ifndef Kros_Core_Symbolic_Opaques_OpaqueConstructor_hpp
#define Kros_Core_Symbolic_Opaques_OpaqueConstructor_hpp

#include <Kros/Utils/Hash/hash.hpp>

#include <Kros/Core/Symbolic/Object.hpp>
#include "ConstructorInfo.hpp"
#include "OpaqueConstructorFunc.hpp"

namespace Kros::Core
{
	class FiatDataClass;

	struct OpaqueConstructor
	{
		public:
			using direct_bases = std::tuple<>;

			static FiatDataClass symbolic_type();

			OpaqueConstructorFunc Function;
			Object Argument;

			OpaqueConstructor(OpaqueConstructorFunc function, Object argument);
			explicit OpaqueConstructor(const Struct& other);

			explicit operator Struct() const;

			bool operator ==(const OpaqueConstructor& rhs) const;
			bool operator !=(const OpaqueConstructor& rhs) const;

			size_t hash_code() const;
			std::string to_string() const;

			ConstructorInfo GetInfo() const;
			OpaqueClass GetConstructedClass() const;
	};

	inline OpaqueConstructor::OpaqueConstructor(OpaqueConstructorFunc function, Object argument) :
		Function(std::move(function)),
		Argument(std::move(argument))
	{
	}

	inline bool OpaqueConstructor::operator ==(const OpaqueConstructor& rhs) const
	{
		return
			(Function == rhs.Function) and
			(Argument == rhs.Argument);
	}

	inline bool OpaqueConstructor::operator !=(const OpaqueConstructor& rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t OpaqueConstructor::hash_code() const
	{
		return Utils::combined_hash(Function, Argument);
	}

	inline ConstructorInfo OpaqueConstructor::GetInfo() const
	{
		return Function.GetInfo();
	}

	inline OpaqueClass OpaqueConstructor::GetConstructedClass() const
	{
		return Function.GetConstructedClass();
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::OpaqueConstructor>
	{
		inline size_t operator ()(const Kros::Core::OpaqueConstructor& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

#endif
