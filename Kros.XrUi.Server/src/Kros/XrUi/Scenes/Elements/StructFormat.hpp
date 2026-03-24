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

// HACK: Avoid include problems.
#include "StructFormatInfo.hpp"

#ifndef Kros_XrUi_Scenes_Elements_StructFormat_hpp
#define Kros_XrUi_Scenes_Elements_StructFormat_hpp

#include <boost/flyweight.hpp>

namespace Kros::XrUi::Scenes
{
	class StructFormat
	{
		public:
			StructFormat();
			StructFormat(size_t size, Utils::array_view<StructFormatField> fields);
			StructFormat(Utils::array_view<StructFormatField> fields);
			StructFormat(size_t size, std::initializer_list<StructFormatField> fields);
			StructFormat(std::initializer_list<StructFormatField> fields);

			StructFormat(Aux::Media::Video::PixelImageEncoding encoding);

			explicit operator Aux::Media::Video::PixelImageEncoding() const;

			constexpr bool operator ==(const StructFormat& rhs) const;
			constexpr bool operator !=(const StructFormat& rhs) const;

			size_t hash_code() const;

			constexpr size_t GetSize() const;
			constexpr size_t GetSizeInBits() const;
			constexpr size_t GetSizeInBytes() const;
			constexpr const std::vector<StructFormatField>& GetFields() const;
			const StructFormatField* TryGetField(Attribute attribute) const;
			// TODO: Merge AttributeReference into StructFormatField.
			std::optional<AttributeReference> TryGetAttributeReference(Attribute attribute) const;
		private:
			boost::flyweights::flyweight<StructFormatInfo> mInfo;
	};
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::StructFormat>
	{
		size_t operator ()(const Kros::XrUi::Scenes::StructFormat& obj) const
		{
			return obj.hash_code();
		}
	};
}

#include "AttributeReference.hpp"

namespace Kros::XrUi::Scenes
{
	inline StructFormat::StructFormat() :
		StructFormat(0, Utils::array_view<StructFormatField>(nullptr, 0))
	{
	}

	inline StructFormat::StructFormat(size_t size, Utils::array_view<StructFormatField> fields) :
		mInfo(size, std::move(fields))
	{
	}

	inline StructFormat::StructFormat(Utils::array_view<StructFormatField> fields) :
		mInfo(std::move(fields))
	{
	}

	inline StructFormat::StructFormat(size_t size, std::initializer_list<StructFormatField> fields) :
		mInfo(size, std::move(fields))
	{
	}

	inline StructFormat::StructFormat(std::initializer_list<StructFormatField> fields) :
		mInfo(std::move(fields))
	{
	}

	inline StructFormat::StructFormat(Aux::Media::Video::PixelImageEncoding encoding) :
		mInfo(encoding)
	{
	}

	inline StructFormat::operator Aux::Media::Video::PixelImageEncoding() const
	{
		return Aux::Media::Video::PixelImageEncoding(mInfo.get());
	}

	inline constexpr bool StructFormat::operator ==(const StructFormat& rhs) const
	{
		return mInfo == rhs.mInfo;
	}

	inline constexpr bool StructFormat::operator !=(const StructFormat& rhs) const
	{
		return mInfo != rhs.mInfo;
	}

	inline size_t StructFormat::hash_code() const
	{
		return mInfo.get().GetSize();
	}

	inline constexpr size_t StructFormat::GetSize() const
	{
		return mInfo.get().GetSize();
	}

	inline constexpr size_t StructFormat::GetSizeInBits() const
	{
		return mInfo.get().GetSizeInBits();
	}

	inline constexpr size_t StructFormat::GetSizeInBytes() const
	{
		return mInfo.get().GetSizeInBytes();
	}

	inline constexpr const std::vector<StructFormatField>& StructFormat::GetFields() const
	{
		return mInfo.get().GetFields();
	}

	inline const StructFormatField* StructFormat::TryGetField(Attribute attribute) const
	{
		return mInfo.get().TryGetField(std::move(attribute));
	}

	inline std::optional<AttributeReference> StructFormat::TryGetAttributeReference(Attribute attribute) const
	{
		return mInfo.get().TryGetAttributeReference(std::move(attribute));
	}
}

#endif
