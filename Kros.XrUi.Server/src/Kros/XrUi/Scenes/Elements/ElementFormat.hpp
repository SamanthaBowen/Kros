#ifndef Kros_XrUi_Scenes_Elements_ElementFormat_hpp
#define Kros_XrUi_Scenes_Elements_ElementFormat_hpp

#include <variant>
#include <vector>
#include <boost/flyweight/flyweight.hpp>
#include <Kros/Utils/offset_of.hpp>
#include <Kros/Aux/Media/Video/PixelImageEncoding.hpp>

#include "Attribute.hpp"
#include "ElementFieldTraits.hpp"
#include "ScalarFormat.hpp"

namespace Kros::XrUi::Scenes
{
	struct ElementFormatField;	

	struct ElementFormat
	{
		public:
			ElementFormat(size_t size, std::vector<ElementFormatField> fields);
			ElementFormat(std::vector<ElementFormatField> fields);

			ElementFormat(Aux::Media::Video::PixelImageEncoding encoding);

			template <size_t N>
			ElementFormat(size_t size, const std::array<ElementFormatField, N>& fields);

			explicit operator Aux::Media::Video::PixelImageEncoding() const;

			constexpr bool operator ==(const ElementFormat &rhs) const;
			constexpr bool operator !=(const ElementFormat &rhs) const;

			constexpr size_t GetSize() const;
			constexpr size_t GetSizeInBits() const;
			constexpr const std::vector<ElementFormatField> &GetFields() const;
		private:
			size_t mSize;
			std::vector<ElementFormatField> mFields;
	};

	struct ElementFormatField
	{
		Attribute Attribute;
		size_t OffsetInBits;
		std::variant<ScalarFormatInfo, ElementFormat> Format;

		constexpr ElementFormatField(size_t offsetInBits, struct Attribute attribute, ScalarFormat format);
		ElementFormatField(size_t offsetInBits, struct Attribute attribute, const ElementFormat& format);

		constexpr bool operator ==(const ElementFormatField &rhs) const;
		constexpr bool operator !=(const ElementFormatField &rhs) const;

		template <typename T, typename U>
		constexpr ElementFormatField(struct Attribute attribute, U (T::*field));

		size_t GetSizeInBits() const;
	};

	template <typename T>
	struct ElementTraits;

	template <typename T>
	struct ElementFieldTraits
	{
		inline static ElementFormat Format =
			ElementFormat
			{
				sizeof(T),
				ElementTraits<T>::Fields
			};
	};

	inline constexpr ElementFormatField::ElementFormatField(size_t offsetInBits, struct Attribute attribute, ScalarFormat format) :
		Attribute(std::move(attribute)),
		OffsetInBits(offsetInBits),
		Format(std::move(format))
	{
	}

	inline ElementFormatField::ElementFormatField(size_t offsetInBits, struct Attribute attribute, const ElementFormat& format) :
		Attribute(std::move(attribute)),
		OffsetInBits(offsetInBits),
		Format(std::move(format))
	{
	}

	template <typename T, typename U>
	inline constexpr ElementFormatField::ElementFormatField(struct Attribute attribute, U (T::*field)) :
		Attribute(std::move(attribute)),
		OffsetInBits(8 * Utils::offset_of(field) / sizeof(uint8_t)),
		Format(ElementFieldTraits<U>::Format)
	{
	}

	inline constexpr bool ElementFormatField::operator ==(const ElementFormatField &rhs) const
	{
		return
			(Attribute == rhs.Attribute) and
			(OffsetInBits == rhs.OffsetInBits) and
			(Format == rhs.Format);
	}

	inline constexpr bool ElementFormatField::operator !=(const ElementFormatField &rhs) const
	{
		return !(*this == rhs);
	}

	inline size_t ElementFormatField::GetSizeInBits() const
	{
		return
			std::visit
			(
				[](auto&& f) -> size_t
				{
					if constexpr (std::is_same_v<std::decay_t<decltype(f)>, boost::flyweights::flyweight<ElementFormat>>)
						return f.get().GetSizeInBits();
					else
						return f.GetSizeInBits();
				},
				Format
			);
	}

	template <size_t N>
	inline ElementFormat::ElementFormat(size_t size, const std::array<ElementFormatField, N> &fields) :
		ElementFormat(size, std::vector<ElementFormatField>(fields.begin(), fields.end()))
	{
	}

	inline constexpr bool ElementFormat::operator ==(const ElementFormat &rhs) const
	{
		return
			(mSize == rhs.mSize) and
			(mFields == rhs.mFields);
	}

	inline constexpr bool ElementFormat::operator !=(const ElementFormat &rhs) const
	{
		return !(*this == rhs);
	}

	inline constexpr size_t ElementFormat::GetSize() const
	{
		return mSize;
	}

	inline constexpr size_t ElementFormat::GetSizeInBits() const
	{
		return 8 * mSize / sizeof(uint8_t);
	}

	inline constexpr const std::vector<ElementFormatField> &ElementFormat::GetFields() const
	{
		return mFields;
	}
}

#include "Pixel.hpp"
#include "Spatial.hpp"

#endif
