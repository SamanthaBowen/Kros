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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_Resources_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_Resources_hpp

#include <filesystem>
#include <boost/uuid/uuid.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct ObjectCaster<std::filesystem::path>
	{
		static bool Is(const Object& obj);
		static std::filesystem::path FromObject(const Object &obj);
		static Object ToObject(const std::filesystem::path& obj);
	};

	template <>
	struct ObjectCaster<boost::uuids::uuid>
	{
		static bool Is(const Object& obj);
		static boost::uuids::uuid FromObject(const Object &obj);
		static Object ToObject(const boost::uuids::uuid& obj);
	};
}

#endif
