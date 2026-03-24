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

#ifndef Kros_Core_Symbolic_detail_ObjectEncodingType_hpp
#define Kros_Core_Symbolic_detail_ObjectEncodingType_hpp

#include <vector>
#include <Kros/Utils/array_view.hpp>

#include "Kros/Core/Symbolic/DataClass.hpp"
#include "Kros/Core/Symbolic/detail/FiatDataClass.hpp"

#include "ObjectPrimitiveType.hpp"

namespace Kros::Core::detail
{
	struct ObjectDataMeta;
	struct ObjectDataView;

	class ObjectEncodingType
	{
		public:
			ObjectEncodingType(ObjectPrimitiveType other);
			ObjectEncodingType(FiatDataClass other);
			ObjectEncodingType(DataClass other);
			// TODO: Cast from DataClass should check if it's a FiatDataClass first.

			ObjectEncodingType(std::in_place_type_t<FiatDataClass> tag, FiatDataClass other);
			ObjectEncodingType(std::in_place_type_t<DataClass> tag, DataClass value);

			bool operator ==(const ObjectEncodingType& rhs) const;
			bool operator !=(const ObjectEncodingType& rhs) const;

			size_t hash_code() const;

			// TODO: Replace return type with std::strong_ordering.
			int arbitrary_compare(const ObjectEncodingType& rhs) const;

			ObjectPrimitiveType GetPrimitiveType() const;
			DataClass GetDataClass() const;

			void SkipObjectData(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta, ObjectDataMeta* outMeta) const;
			ObjectData ReadObjectData(Utils::array_view<uint8_t>& data, const ObjectDataMeta* meta) const;
			void Write(std::vector<uint8_t>& data, ObjectDataMeta* meta, ObjectDataView obj) const;
		private:
			std::variant<ObjectPrimitiveType, FiatDataClass, DataClass> mValue;

			bool GetIsPrimitiveType() const;
	};

	inline bool ObjectEncodingType::operator ==(const ObjectEncodingType& rhs) const
	{
		return mValue == rhs.mValue;
	}

	inline bool ObjectEncodingType::operator !=(const ObjectEncodingType& rhs) const
	{
		return mValue != rhs.mValue;
	}

	inline int ObjectEncodingType::arbitrary_compare(const ObjectEncodingType& rhs) const
	{
		if (GetIsPrimitiveType())
		{
			if (rhs.GetIsPrimitiveType())
			{
				// TODO: Replace with <=>.
				if (GetPrimitiveType() < rhs.GetPrimitiveType())
					return -1;
				else if (GetPrimitiveType() > rhs.GetPrimitiveType())
					return 1;
				else
					return 0;
			}
			else
				return -1;
		}
		else if (rhs.GetIsPrimitiveType())
			return 1;
		else
			return GetDataClass().arbitrary_compare(rhs.GetDataClass());
	}
}

namespace std
{
	template <>
	struct hash<Kros::Core::detail::ObjectEncodingType>
	{
		inline size_t operator ()(const Kros::Core::detail::ObjectEncodingType& obj) const
		{
			return obj.hash_code();
		}
	};
}

#endif
