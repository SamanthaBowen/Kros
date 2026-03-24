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

#ifndef Kros_Core_Symbolic_detail_SymbolicTraits_IntrusiveDataClass_hpp
#define Kros_Core_Symbolic_detail_SymbolicTraits_IntrusiveDataClass_hpp

#include "Base.hpp"
#include "Kros/Core/Symbolic/Standard/Structures.hpp"

namespace Kros::Core
{
	class DataClass;
	struct DataClassInfo;
	class Object;
	class Struct;

	template <typename T>
	struct SymbolicTraits
	<
		T,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(T::symbolic_type()), DataClass> and
			std::is_constructible_v<Struct, T> and
			std::is_constructible_v<T, Struct>
		>
	>
	{
		public:
			using DirectBases = T::direct_bases;

			inline static auto GetType()
			{
				return T::symbolic_type();
			}

			// For Custom Data Classes
			static DataClassInfo GetInfo();
			static Object GetCanonicalFieldValue(const T& obj, Symbol field);
			static T InstanceFromCanonical(Symbol field, Object value);

			inline static std::vector<Symbol> GetCanonicalFields()
			{
				return { Standard::Struct::symbol() };
			}
	};
}

#include "Kros/Core/Symbolic/DataClassInfo.hpp"
#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/Struct.hpp"
#include "Kros/Core/Symbolic/detail/DataClassManager.hpp"

namespace Kros::Core
{
	template <typename T>
	inline DataClassInfo SymbolicTraits
	<
		T,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(T::symbolic_type()), DataClass> and
			std::is_constructible_v<Struct, T> and
			std::is_constructible_v<T, Struct>
		>
	>::GetInfo()
	{
		return detail::DataClassManager::GenerateInfo<T>();
	}

	template <typename T>
	inline Object SymbolicTraits
	<
		T,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(T::symbolic_type()), DataClass> and
			std::is_constructible_v<Struct, T> and
			std::is_constructible_v<T, Struct>
		>
	>::GetCanonicalFieldValue(const T& obj, Symbol field)
	{
		if (field == Standard::Struct::symbol())
			return Struct(obj);
		else
			throw std::invalid_argument("Not a supported Canonical Field.");
	}

	template <typename T>
	inline T
	SymbolicTraits
	<
		T,
		std::enable_if_t
		<
			std::is_convertible_v<decltype(T::symbolic_type()), DataClass> and
			std::is_constructible_v<Struct, T> and
			std::is_constructible_v<T, Struct>
		>
	>::InstanceFromCanonical(Symbol field, Object value)
	{
		if (field == Standard::Struct::symbol())
			return T(detail::ObjectCaster<Struct>::FromObject(std::move(value)));
		else
			throw std::invalid_argument("Not a supported Canonical Field.");
	}
}

#endif
