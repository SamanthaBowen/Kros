#ifndef Kros_XrUi_Scenes_Elements_StructFormat_hpp
#define Kros_XrUi_Scenes_Elements_StructFormat_hpp

#include <array>
#include <vector>
#include <Kros/Utils/offset_of.hpp>
#include <Kros/Aux/Media/Video/PixelImageEncoding.hpp>

#include "Attribute.hpp"

namespace Kros::XrUi::Scenes
{
	class AttributeReference;
	struct StructFormatField;

	class StructFormat
	{
		public:
			StructFormat();
			StructFormat(size_t size, std::vector<StructFormatField> fields);
			StructFormat(std::vector<StructFormatField> fields);

			StructFormat(Aux::Media::Video::PixelImageEncoding encoding);

			template <size_t N>
			StructFormat(size_t size, const std::array<StructFormatField, N>& fields);

			explicit operator Aux::Media::Video::PixelImageEncoding() const;

			constexpr bool operator ==(const StructFormat &rhs) const;
			constexpr bool operator !=(const StructFormat &rhs) const;

			constexpr size_t GetSize() const;
			constexpr size_t GetSizeInBits() const;
			constexpr size_t GetSizeInBytes() const;
			constexpr const std::vector<StructFormatField> &GetFields() const;
			const StructFormatField* TryGetField(Attribute attribute) const;
			// TODO: Merge AttributeReference into StructFormatField.
			std::optional<AttributeReference> TryGetAttributeReference(Attribute attribute) const;
		private:
			size_t mSize;
			std::vector<StructFormatField> mFields;
	};

	inline StructFormat::StructFormat() :
		mSize(0)
	{
	}

	template <size_t N>
	inline StructFormat::StructFormat(size_t size, const std::array<StructFormatField, N> &fields) :
		StructFormat(size, std::vector<StructFormatField>(fields.begin(), fields.end()))
	{
	}

	inline constexpr bool StructFormat::operator ==(const StructFormat &rhs) const
	{
		return
			(mSize == rhs.mSize) and
			(mFields == rhs.mFields);
	}

	inline constexpr bool StructFormat::operator !=(const StructFormat &rhs) const
	{
		return !(*this == rhs);
	}

	inline constexpr size_t StructFormat::GetSize() const
	{
		return mSize;
	}

	inline constexpr size_t StructFormat::GetSizeInBits() const
	{
		return 8 * mSize / sizeof(uint8_t);
	}

	inline constexpr size_t StructFormat::GetSizeInBytes() const
	{
		return mSize / sizeof(uint8_t);
	}

	inline constexpr const std::vector<StructFormatField> &StructFormat::GetFields() const
	{
		return mFields;
	}
}

#include "ElementFormat.hpp"
#include "StructFormatField.hpp"
#include "AttributeReference.hpp"

namespace Kros::XrUi::Scenes
{
	inline const StructFormatField* StructFormat::TryGetField(Attribute attribute) const
	{
		for (const auto& field : mFields)
		{
			if (field.Attribute == attribute)
				return &field;
		}

		return nullptr;
	}
}

#endif
