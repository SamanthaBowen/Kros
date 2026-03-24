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

#ifndef Kros_XrUi_Styling_Groups_ColorStyleSpec_hpp
#define Kros_XrUi_Styling_Groups_ColorStyleSpec_hpp

#include "ColorStyle.hpp"
#include "../ColoraSpec.hpp"

namespace Kros::XrUi::Styling
{
	struct ColorStyleSpec
	{
		static const ColorStyleSpec Inherit;

		ColoraSpec Color;
		ColoraSpec BackgroundColor;
		ColoraSpec AccentColor;
		ColoraSpec TextColor;

		constexpr ColorStyleSpec();
		constexpr ColorStyleSpec(const ColorStyle &other);

		constexpr ColorStyleSpec(const ColoraSpec &color);
		constexpr ColorStyleSpec(const ColoraSpec &color, const ColoraSpec &backgroundColor);

		constexpr ColorStyleSpec
		(
			const ColoraSpec &color,
			const ColoraSpec &backgroundColor,
			const ColoraSpec &accentColor
		);

		constexpr ColorStyleSpec
		(
			const ColoraSpec &color,
			const ColoraSpec &backgroundColor,
			const ColoraSpec &accentColor,
			const ColoraSpec &textColor
		);

		constexpr explicit operator ColorStyle() const;

		/* TODO: 
		bool operator ==(const ColorStyle &rhs) const;
		bool operator !=(const ColorStyle &rhs) const;
		*/

		constexpr bool GetIsDefault() const;
		constexpr bool GetIsFullySpecified() const;
		constexpr ColorStyleSpec GetCascaded(const ColorStyleSpec &upper) const;
		constexpr void Cascade(const ColorStyleSpec &upper);
		ColorStyle Compute(std::optional<std::reference_wrapper<const ColorStyle>> parent) const;
	};

	inline constexpr ColorStyleSpec::ColorStyleSpec()
	{
	}

	inline constexpr ColorStyleSpec::ColorStyleSpec(const ColoraSpec &color) :
		Color(color)
	{
	}

	inline constexpr ColorStyleSpec::ColorStyleSpec(const ColoraSpec &color, const ColoraSpec &backgroundColor) :
		Color(color),
		BackgroundColor(backgroundColor)
	{
	}

	inline constexpr ColorStyleSpec::ColorStyleSpec
	(
		const ColoraSpec &color,
		const ColoraSpec &backgroundColor,
		const ColoraSpec &accentColor
	) :
		Color(color),
		BackgroundColor(backgroundColor),
		AccentColor(accentColor)
	{
	}

	inline constexpr ColorStyleSpec::ColorStyleSpec
	(
		const ColoraSpec &color,
		const ColoraSpec &backgroundColor,
		const ColoraSpec &accentColor,
		const ColoraSpec &textColor
	) :
		Color(color),
		BackgroundColor(backgroundColor),
		AccentColor(accentColor),
		TextColor(textColor)
	{
	}

	inline constexpr ColorStyleSpec::ColorStyleSpec(const ColorStyle &other) :
		Color(other.Color),
		BackgroundColor(other.BackgroundColor),
		AccentColor(other.AccentColor),
		TextColor(other.TextColor)
	{
	}

	inline constexpr const ColorStyleSpec ColorStyleSpec::Inherit
	{
		ColoraSpec::Inherit, ColoraSpec::Inherit, ColoraSpec::Inherit, ColoraSpec::Inherit
	};

	inline constexpr ColorStyleSpec::operator ColorStyle() const
	{
		return
			ColorStyle
			{
				Aux::Graphics::Colors::Colora(Color),
				Aux::Graphics::Colors::Colora(BackgroundColor),
				Aux::Graphics::Colors::Colora(AccentColor),
				Aux::Graphics::Colors::Colora(TextColor)
			};
	}

	inline constexpr bool ColorStyleSpec::GetIsDefault() const
	{
		return
			(Color == ColoraSpec::Unspecified) and
			(BackgroundColor == ColoraSpec::Unspecified) and
			(AccentColor == ColoraSpec::Unspecified) and
			(TextColor == ColoraSpec::Unspecified);
	}

	inline constexpr bool ColorStyleSpec::GetIsFullySpecified() const
	{
		return
			Color.GetIsFullySpecified() and
			BackgroundColor.GetIsFullySpecified() and
			AccentColor.GetIsFullySpecified() and
			TextColor.GetIsFullySpecified();
	}

	inline constexpr ColorStyleSpec ColorStyleSpec::GetCascaded(const ColorStyleSpec &upper) const
	{
		return
			ColorStyleSpec
			{
				Color.GetCascaded(upper.Color),
				BackgroundColor.GetCascaded(upper.BackgroundColor),
				AccentColor.GetCascaded(upper.AccentColor),
				TextColor.GetCascaded(upper.TextColor)
			};
	}

	inline constexpr void ColorStyleSpec::Cascade(const ColorStyleSpec &upper)
	{
		Color.Cascade(upper.Color);
		BackgroundColor.Cascade(upper.BackgroundColor);
		AccentColor.Cascade(upper.AccentColor);
		TextColor.Cascade(upper.TextColor);
	}

	inline ColorStyle ColorStyleSpec::Compute(std::optional<std::reference_wrapper<const ColorStyle>> parent) const
	{
		return
			ColorStyle
			{
				Color.Compute(parent, parent ? parent->get().Color : std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>>(std::nullopt)),
				BackgroundColor.Compute(parent, parent ? parent->get().BackgroundColor : std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>>(std::nullopt)),
				AccentColor.Compute(parent, parent ? parent->get().AccentColor : std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>>(std::nullopt)),
				TextColor.Compute(parent, parent ? parent->get().TextColor : std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>>(std::nullopt))
			};
	}
}

#endif
