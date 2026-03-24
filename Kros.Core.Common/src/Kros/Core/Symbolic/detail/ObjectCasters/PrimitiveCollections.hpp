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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_PrimitiveCollections_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_PrimitiveCollections_hpp

#include <vector>
#include <map>
#include <set>
#include <unordered_map>
#include <unordered_set>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<std::vector<Object>>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const std::vector<Object>& val);
		static std::vector<Object> FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<std::unordered_multiset<Object>>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const std::unordered_multiset<Object>& val);
		static std::unordered_multiset<Object> FromObject(const Object& obj);
	};

	template <>
	struct ObjectCaster<std::unordered_set<Object>>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const std::unordered_set<Object>& val);
		static std::unordered_set<Object> FromObject(const Object& obj);
	};

	template <typename Hash>
	struct ObjectCaster<std::unordered_map<Object, Object, Hash>>
	{
		static bool Is(const Object& obj);
		static Object ToObject(const std::unordered_map<Object, Object, Hash>& val);
		static std::unordered_map<Object, Object, Hash> FromObject(const Object& obj);
	};
}

#endif
