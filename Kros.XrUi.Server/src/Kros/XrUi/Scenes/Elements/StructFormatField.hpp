#ifndef Kros_XrUi_Scenes_Elements_StructFormatField_hpp
#define Kros_XrUi_Scenes_Elements_StructFormatField_hpp

#include <Kros/Utils/offset_of.hpp>
#include <Kros/Utils/Math/Functions.hpp>

#include "Attribute.hpp"
#include "ElementFormat.hpp"

namespace Kros::XrUi::Scenes
{
	template <typename T, typename Enable = void>
	struct ElementTraits;

	struct StructFormatField
	{
		Attribute Attribute;
		size_t OffsetInBits;
		ElementFormat Format;

		StructFormatField(size_t offsetInBits, struct Attribute attribute, ElementFormat format);

		template <typename T, typename U>
		constexpr StructFormatField(struct Attribute attribute, U (T::*field));

		template <typename T, typename U, size_t L>
		constexpr StructFormatField(struct Attribute attribute, U (T::*field) [L]);

		constexpr bool operator ==(const StructFormatField &rhs) const;
		constexpr bool operator !=(const StructFormatField &rhs) const;

		constexpr std::optional<size_t> TryGetOffsetInBytes() const;
	};

	inline StructFormatField::StructFormatField(size_t offsetInBits, struct Attribute attribute, ElementFormat format) :
		Attribute(std::move(attribute)),
		OffsetInBits(offsetInBits),
		Format(std::move(format))
	{
	}

	template <typename T, typename U>
	inline constexpr StructFormatField::StructFormatField(struct Attribute attribute, U (T::*field)) :
		Attribute(std::move(attribute)),
		OffsetInBits(8 * Utils::offset_of(field) / sizeof(uint8_t)),
		Format(ElementTraits<U>::GetFormat())
	{
	}

	template <typename T, typename U, size_t L>
	inline constexpr StructFormatField::StructFormatField(struct Attribute attribute, U (T::*field) [L]) :
		Attribute(std::move(attribute)),
		OffsetInBits(8 * Utils::offset_of(field) / sizeof(uint8_t)),
		Format(ElementTraits<U>::GetVectorFormat(L))
	{
	}

	inline constexpr bool StructFormatField::operator ==(const StructFormatField &rhs) const
	{
		return
			(Attribute == rhs.Attribute) and
			(OffsetInBits == rhs.OffsetInBits) and
			(Format == rhs.Format);
	}

	inline constexpr bool StructFormatField::operator !=(const StructFormatField &rhs) const
	{
		return !(*this == rhs);
	}

	inline constexpr std::optional<size_t> StructFormatField::TryGetOffsetInBytes() const
	{
		return Utils::Math::try_divide_evenly(OffsetInBits, 8);
	}
}

#include "ElementFormat.hpp"
#include "ElementTraits.hpp"

#endif
