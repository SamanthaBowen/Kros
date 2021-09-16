#ifndef Kros_XrUi_Scenes_Elements_ElementFormat_hpp
#define Kros_XrUi_Scenes_Elements_ElementFormat_hpp

#include <boost/container/small_vector.hpp>
#include <Kros/Utils/offset_of.hpp>

#include "Attribute.hpp"
#include "ScalarEncoding.hpp"

namespace Kros::XrUi::Scenes
{
	struct ElementFormatField
	{
		size_t OffsetInBits;
		ScalarEncoding Encoding;
		Attribute Attribute;

		constexpr ElementFormatField(size_t offsetInBits, ScalarEncoding encoding, struct Attribute attribute);

		template <typename T, typename U>
		constexpr ElementFormatField(U (T::*field), struct Attribute attribute);

		bool operator ==(ElementFormatField rhs) const;
		bool operator !=(ElementFormatField rhs) const;
	};

	struct ElementFormat
	{
		size_t Size;
		boost::container::small_vector<ElementFormatField, 4> Fields;

		ElementFormat();
		ElementFormat(size_t size, boost::container::small_vector<ElementFormatField, 4> fields);

		template <size_t N>
		ElementFormat(size_t size, const std::array<ElementFormatField, N> fields);

		bool operator ==(ElementFormat rhs) const;
		bool operator !=(ElementFormat rhs) const;
	};

	inline constexpr ElementFormatField::ElementFormatField(size_t offsetInBits, ScalarEncoding encoding, struct Attribute attribute) :
		OffsetInBits(offsetInBits),
		Encoding(encoding),
		Attribute(attribute)
	{
	}

	template <typename T, typename U>
	inline constexpr ElementFormatField::ElementFormatField(U (T::*field), struct Attribute attribute) :
		OffsetInBits(8 * Utils::offset_of(field) / sizeof(uint8_t)),
		Encoding(ScalarTraits<U>::Encoding),
		Attribute(attribute)
	{
	}

	inline bool ElementFormatField::operator ==(ElementFormatField rhs) const
	{
		return
			(OffsetInBits == rhs.OffsetInBits) and
			(Encoding == rhs.Encoding) and
			(Attribute == rhs.Attribute);
	}

	inline bool ElementFormatField::operator !=(ElementFormatField rhs) const
	{
		return !(*this == rhs);
	}

	inline ElementFormat::ElementFormat() :
		Size(0)
	{
	}

	inline ElementFormat::ElementFormat(size_t size, boost::container::small_vector<ElementFormatField, 4> fields) :
		Size(size),
		Fields(std::move(fields))
	{
	}

	template <size_t N>
	inline ElementFormat::ElementFormat(size_t size, const std::array<ElementFormatField, N> fields) :
		Size(size),
		Fields(fields.begin(), fields.end())
	{
	}

	inline bool ElementFormat::operator ==(ElementFormat rhs) const
	{
		return
			(Size == rhs.Size) and
			(Fields == rhs.Fields);
	}

	inline bool ElementFormat::operator !=(ElementFormat rhs) const
	{
		return !(*this == rhs);
	}
}

#endif
