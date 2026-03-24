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

#ifndef Kros_XrUi_Styling_Groups_ColorStyle_hpp
#define Kros_XrUi_Styling_Groups_ColorStyle_hpp

#include <Kros/Utils/Hash/hash.hpp>
#include <Kros/Aux/Graphics/Colors/Color.hpp>

namespace Kros::XrUi::Styling
{
	struct ColorStyle
	{
		Aux::Graphics::Colors::Colora Color;			//!< Foreground Color
		Aux::Graphics::Colors::Colora BackgroundColor;	//!< Background Color
		Aux::Graphics::Colors::Colora AccentColor;		//!< Accent Color
		Aux::Graphics::Colors::Colora TextColor;		//!< Text Color

		constexpr ColorStyle();

		constexpr ColorStyle
		(
			Aux::Graphics::Colors::Colora color,
			Aux::Graphics::Colors::Colora backgroundColor,
			Aux::Graphics::Colors::Colora accentColor,
			Aux::Graphics::Colors::Colora textColor
		);

		bool operator ==(const ColorStyle &rhs) const;
		bool operator !=(const ColorStyle &rhs) const;

		size_t hash_code() const;
	};

	inline constexpr ColorStyle::ColorStyle() :
		Color({ 0.5, 0.5, 0.5, 1.0 }),
		BackgroundColor({ 0.5, 0.5, 0.5, 1.0 }),
		AccentColor({ 0.5, 0.5, 0.5, 1.0 }),
		TextColor({ 0.0, 0.0, 0.0, 1.0 })
	{
	}

	inline constexpr ColorStyle::ColorStyle
	(
		Aux::Graphics::Colors::Colora color,
		Aux::Graphics::Colors::Colora backgroundColor,
		Aux::Graphics::Colors::Colora accentColor,
		Aux::Graphics::Colors::Colora textColor
	) :
		Color(color),
		BackgroundColor(backgroundColor),
		AccentColor(accentColor),
		TextColor(textColor)
	{
	}

	inline bool ColorStyle::operator ==(const ColorStyle &rhs) const
	{
		return
			Color == rhs.Color and
			BackgroundColor == rhs.BackgroundColor and
			AccentColor == rhs.AccentColor and
			TextColor == rhs.TextColor;
	}

	inline bool ColorStyle::operator !=(const ColorStyle &rhs) const
	{
		return
			Color != rhs.Color or
			BackgroundColor != rhs.BackgroundColor or
			AccentColor != rhs.AccentColor or
			TextColor != rhs.TextColor;
	}

	inline size_t ColorStyle::hash_code() const
	{
		return Utils::combined_hash(Color, BackgroundColor, AccentColor, TextColor);
	}
}

namespace std
{
	template <>
	struct hash<Kros::XrUi::Styling::ColorStyle>
	{
		inline size_t operator ()(const Kros::XrUi::Styling::ColorStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
