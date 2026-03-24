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

#ifndef Kros_Core_Symbolic_detail_ObjectCasters_GeneratedPrimitive_hpp
#define Kros_Core_Symbolic_detail_ObjectCasters_GeneratedPrimitive_hpp

#include "Kros/Core/Symbolic/Object.hpp"
#include "Kros/Core/Symbolic/detail/ObjectEncodingType.hpp"
#include "Kros/Core/Symbolic/detail/Serializers/Base.hpp"

namespace Kros::Core::detail
{
	template <typename T, ObjectPrimitiveType PrimitiveType>
	struct GeneratedPrimitiveObjectCaster
	{
		inline static bool Is(const Object& obj)
		{
			return obj.mData.Type == PrimitiveType;
		}

		inline static Object ToObject(const T& val)
		{
			std::vector<uint8_t> data;
			ObjectDataMeta meta;
			Serializer<T>::Write(data, &meta, val);
			return ObjectData(PrimitiveType, std::move(data), std::move(meta));
		}

		inline static T FromObject(const Object& obj)
		{
			if (obj.mData.Type == PrimitiveType)
			{
				Utils::array_view<uint8_t> data = obj.mData.CanonicalEncoded;
				return Serializer<T>::Read(data, &obj.mData.Meta);
			}
			else
				throw std::bad_cast();
		}
	};
}

#endif
