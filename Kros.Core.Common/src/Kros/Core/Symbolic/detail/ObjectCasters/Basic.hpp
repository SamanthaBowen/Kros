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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Basic_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Basic_hpp

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<bool>
	{
		static bool Is(const Object& obj);
		static Object ToObject(bool val);
		static bool FromObject(const Object& obj);
	};
}

#endif
