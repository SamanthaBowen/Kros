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

#ifndef Kros_Core_Symbolic_detail_Serializer_hpp
#define Kros_Core_Symbolic_detail_Serializer_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Serializers/Base.hpp"
#include "Serializers/Basic.hpp"
#include "Serializers/Collections.hpp"
#include "Serializers/Functions.hpp"
#include "Serializers/Integers.hpp"
#include "Serializers/Structures.hpp"
#include "Serializers/Object.hpp"
#include "Serializers/Opaques.hpp"
#include "Serializers/Reflection.hpp"
#include "Serializers/Resources.hpp"
#include "Serializers/Text.hpp"
#include "Serializers/Types.hpp"
#include "Serializers/Misc.hpp"

namespace Kros::Core
{
	class FiatDataClass;
}

namespace Kros::Core::detail
{
	class ObjectEncodingType;

	template <>
	struct Serializer<ObjectEncodingType>
	{
		static ObjectEncodingType Read(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta);
		static void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, const ObjectEncodingType& obj);
	};
}

#endif
