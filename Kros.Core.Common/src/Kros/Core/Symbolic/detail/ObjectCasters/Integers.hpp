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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Integers_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Integers_hpp

#include <cstdint>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<uint8_t>
	{
		static bool Is(const Object& obj);
		static Object ToObject(uint8_t val);
		static uint8_t FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<uint16_t>
	{
		static bool Is(const Object& obj);
		static Object ToObject(uint16_t val);
		static uint16_t FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<uint32_t>
	{
		static bool Is(const Object& obj);
		static Object ToObject(uint32_t val);
		static uint32_t FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<uint64_t>
	{
		static bool Is(const Object& obj);
		static Object ToObject(uint64_t val);
		static uint64_t FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<int8_t>
	{
		static bool Is(const Object& obj);
		static Object ToObject(int8_t val);
		static int8_t FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<int16_t>
	{
		static bool Is(const Object& obj);
		static Object ToObject(int16_t val);
		static int16_t FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<int32_t>
	{
		static bool Is(const Object& obj);
		static Object ToObject(int32_t val);
		static int32_t FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<int64_t>
	{
		static bool Is(const Object& obj);
		static Object ToObject(int64_t val);
		static int64_t FromObject(const Object& obj);
	};
}

#endif
