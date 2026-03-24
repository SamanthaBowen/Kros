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

#ifndef Kros_XrUi_Scenes_Elements_StructFormatInfo_hpp
#define Kros_XrUi_Scenes_Elements_StructFormatInfo_hpp

#include <array>
#include <vector>
#include <boost/flyweight.hpp>
#include <Kros/Utils/array_view.hpp>
#include <Kros/Utils/offset_of.hpp>
#include <Kros/Aux/Media/Video/PixelImageEncoding.hpp>

#include "Attribute.hpp"

namespace Kros::XrUi::Scenes
{
	class AttributeReference;
	struct StructFormatField;

	class StructFormatInfo;

	size_t hash_value(const StructFormatInfo& obj);

	class StructFormatInfo
	{
		public:
			StructFormatInfo();
			StructFormatInfo(size_t size, Utils::array_view<StructFormatField> fields);
			StructFormatInfo(Utils::array_view<StructFormatField> fields);
			StructFormatInfo(size_t size, std::initializer_list<StructFormatField> fields);
			StructFormatInfo(std::initializer_list<StructFormatField> fields);

			StructFormatInfo(Aux::Media::Video::PixelImageEncoding encoding);

			explicit operator Aux::Media::Video::PixelImageEncoding() const;

			constexpr bool operator ==(const StructFormatInfo &rhs) const;
			constexpr bool operator !=(const StructFormatInfo &rhs) const;

			size_t hash_code() const;

			constexpr size_t GetSize() const;
			constexpr size_t GetSizeInBits() const;
			constexpr size_t GetSizeInBytes() const;
			constexpr const std::vector<StructFormatField>& GetFields() const;
			const StructFormatField* TryGetField(Attribute attribute) const;
			// TODO: Merge AttributeReference into StructFormatField.
			std::optional<AttributeReference> TryGetAttributeReference(Attribute attribute) const;
		private:
			struct impl_tag_t {};

			size_t mSize;
			std::vector<StructFormatField> mFields;

			StructFormatInfo(impl_tag_t, size_t size, std::vector<StructFormatField> fields);
			StructFormatInfo(impl_tag_t, std::vector<StructFormatField> fields);
	};
}

#include "StructFormatField.hpp"
#include "AttributeReference.hpp"

namespace Kros::XrUi::Scenes
{
	inline size_t hash_value(const StructFormatInfo& obj)
	{
		return obj.hash_code();
	}

	inline StructFormatInfo::StructFormatInfo() :
		StructFormatInfo(0, Utils::array_view<StructFormatField>(nullptr, 0))
	{
	}

	inline StructFormatInfo::StructFormatInfo(size_t size, std::initializer_list<StructFormatField> fields) :
		StructFormatInfo(impl_tag_t {}, size, std::vector<StructFormatField>(std::move(fields)))
	{
	}

	inline StructFormatInfo::StructFormatInfo(std::initializer_list<StructFormatField> fields) :
		StructFormatInfo(std::vector<StructFormatField>(std::move(fields)))
	{
	}

	inline constexpr bool StructFormatInfo::operator ==(const StructFormatInfo& rhs) const
	{
		return
			(mSize == rhs.mSize) and
			(mFields == rhs.mFields);
	}

	inline constexpr bool StructFormatInfo::operator !=(const StructFormatInfo& rhs) const
	{
		return !(*this == rhs);
	}

	inline constexpr size_t StructFormatInfo::GetSize() const
	{
		return mSize;
	}

	inline constexpr size_t StructFormatInfo::GetSizeInBits() const
	{
		return 8 * GetSize() / sizeof(uint8_t);
	}

	inline constexpr size_t StructFormatInfo::GetSizeInBytes() const
	{
		return GetSize() / sizeof(uint8_t);
	}

	inline constexpr const std::vector<StructFormatField>& StructFormatInfo::GetFields() const
	{
		return mFields;
	}

	inline const StructFormatField* StructFormatInfo::TryGetField(Attribute attribute) const
	{
		for (const auto& field : GetFields())
		{
			if (field.Attribute == attribute)
				return &field;
		}

		return nullptr;
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::StructFormatInfo>
	{
		size_t operator ()(const Kros::XrUi::Scenes::StructFormatInfo& obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
