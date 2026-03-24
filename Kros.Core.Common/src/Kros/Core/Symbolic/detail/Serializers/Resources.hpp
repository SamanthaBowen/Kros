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

#ifndef Kros_Core_Symbolic_detail_Serializers_Resources_hpp
#define Kros_Core_Symbolic_detail_Serializers_Resources_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include <boost/uuid/uuid.hpp>

#include "Base.hpp"

namespace Kros::Core::detail
{
	template <>
	struct Serializer<boost::uuids::uuid>
	{
		static void Skip(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta);
		static boost::uuids::uuid Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, boost::uuids::uuid obj);
	};
}

#endif
