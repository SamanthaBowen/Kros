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

#ifndef Kros_XrUi_Styling_Groups_TextStyle_hpp
#define Kros_XrUi_Styling_Groups_TextStyle_hpp

#include <variant>
#include <Kros/Utils/Hash/hash.hpp>

#include "Kros/XrUi/Geometry/Quantities.hpp"
#include "../LengthSpec.hpp"

namespace Kros::XrUi::Styling
{
	struct TextStyle
	{
		Geometry::Length FontSize;

		constexpr TextStyle();
		constexpr explicit TextStyle(Geometry::Length fontSize);

		bool operator ==(const TextStyle &rhs) const;
		bool operator !=(const TextStyle &rhs) const;

		size_t hash_code() const;
	};

	inline constexpr TextStyle::TextStyle() :
		FontSize(Geometry::Length::from_value(0.015625)) // Just an arbitrary value that should fit nicely within a float.
	{
	}

	inline constexpr TextStyle::TextStyle(Geometry::Length fontSize) :
		FontSize(fontSize)
	{
	}

	inline bool TextStyle::operator ==(const TextStyle &rhs) const
	{
		return
			FontSize == rhs.FontSize;
	}

	inline bool TextStyle::operator !=(const TextStyle &rhs) const
	{
		return
			FontSize != rhs.FontSize;
	}

	inline size_t TextStyle::hash_code() const
	{
		return Utils::combined_hash(FontSize.value());
	}

	struct TextStyleSpec
	{
		static const TextStyleSpec Unspecified;
		static const TextStyleSpec Inherit;

		LengthSpec FontSize;
		
		constexpr TextStyleSpec() = default;
		constexpr TextStyleSpec(TextStyle other);

		// TODO: constexpr
		explicit TextStyleSpec(LengthSpec fontSize);

		constexpr explicit TextStyleSpec(LengthSpecOption fontSize);
		
		constexpr explicit operator TextStyle() const;
		
		/* TODO: 
		constexpr bool operator ==(const TextStyleSpec &rhs) const;
		constexpr bool operator !=(const TextStyleSpec &rhs) const;
		*/
		
		constexpr bool GetIsDefault() const;
		constexpr bool GetIsFullySpecified() const;
		TextStyleSpec GetCascaded(const TextStyleSpec &upper) const;
		constexpr void Cascade(const TextStyleSpec &upper);
		TextStyle Compute(std::optional<std::reference_wrapper<const TextStyle>> parent) const;
	};

	inline constexpr TextStyleSpec::TextStyleSpec(TextStyle other) :
		FontSize(other.FontSize)
	{
	}

	inline TextStyleSpec::TextStyleSpec(LengthSpec fontSize) :
		FontSize(fontSize)
	{
	}

	inline constexpr TextStyleSpec::TextStyleSpec(LengthSpecOption fontSize) :
		FontSize(fontSize)
	{
	}

	inline constexpr const TextStyleSpec TextStyleSpec::Unspecified {};
	inline constexpr const TextStyleSpec TextStyleSpec::Inherit { LengthSpec::Inherit };

	inline constexpr TextStyleSpec::operator TextStyle() const
	{
		return
			TextStyle
			{
				Geometry::Length(FontSize)
			};
	}

	/* TODO: 
	inline constexpr bool TextStyleSpec::operator ==(const TextStyleSpec &rhs) const
	{
		return
			(FontSize == rhs.FontSize);
	}

	inline constexpr bool TextStyleSpec::operator !=(const TextStyleSpec &rhs) const
	{
		return
			(FontSize != rhs.FontSize);
	}
	*/

	inline constexpr bool TextStyleSpec::GetIsDefault() const
	{
		return
			(FontSize == LengthSpec::Unspecified);
	}

	inline constexpr bool TextStyleSpec::GetIsFullySpecified() const
	{
		return
			(FontSize.GetIsFullySpecified());
	}

	inline TextStyleSpec TextStyleSpec::GetCascaded(const TextStyleSpec& upper) const
	{
		return
			TextStyleSpec
			{
				FontSize.GetCascaded(upper.FontSize)
			};
	}

	inline constexpr void TextStyleSpec::Cascade(const TextStyleSpec &upper)
	{
		FontSize.Cascade(upper.FontSize);
	}

	inline TextStyle TextStyleSpec::Compute(std::optional<std::reference_wrapper<const TextStyle>> parent) const
	{
		return
			TextStyle
			{
				FontSize.Compute(parent ? parent->get().FontSize : std::optional<Geometry::Length>(std::nullopt))
			};
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::TextStyle>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::TextStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
