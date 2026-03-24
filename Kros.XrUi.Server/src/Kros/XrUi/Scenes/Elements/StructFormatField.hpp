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

// HACK:
#include "ElementFormat.hpp"

#ifndef Kros_XrUi_Scenes_Elements_StructFormatField_hpp
#define Kros_XrUi_Scenes_Elements_StructFormatField_hpp

#include <Kros/Utils/offset_of.hpp>
#include <Kros/Utils/Math/Functions.hpp>

#include "Attribute.hpp"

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

		size_t hash_code() const;
		std::optional<size_t> TryGetOffsetInBytes() const;
	};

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
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Scenes::StructFormatField>
	{
		inline size_t operator ()(const Kros::XrUi::Scenes::StructFormatField& obj)
		{
			return obj.hash_code();
		}
	};
}

#include "ElementFormat.hpp"
#include "ElementTraits.hpp"

#endif
