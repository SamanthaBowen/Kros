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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Object_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Object_hpp

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<Object>
	{
		inline static bool Is(const Object& obj)
		{
			return true;
		}

		inline static const Object& FromObject(const Object& obj) { return obj; }
		inline static Object& FromObject(Object& obj) { return obj; }
		inline static Object&& FromObject(Object&& obj) { return std::move(obj); }

		inline static const Object& ToObject(const Object& val) { return val; }
		inline static Object& ToObject(Object& val) { return val; }
		inline static Object&& ToObject(Object&& val) { return std::move(val); }
	};
}

#endif
