#ifndef Unicorn_Xr_Styling_Groups_ColorStyle_hpp
#define Unicorn_Xr_Styling_Groups_ColorStyle_hpp

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

namespace Unicorn::Xr::Styling
{
	struct ColorStyle
	{
		Aux::Graphics::Colors::Colora Color;			//!< The foreground color.
		Aux::Graphics::Colors::Colora BackgroundColor;
		Aux::Graphics::Colors::Colora AccentColor;

		constexpr ColorStyle();

		constexpr ColorStyle
		(
			Aux::Graphics::Colors::Colora color,
			Aux::Graphics::Colors::Colora backgroundColor,
			Aux::Graphics::Colors::Colora accentColor
		);

		bool operator ==(const ColorStyle &rhs) const;
		bool operator !=(const ColorStyle &rhs) const;

		size_t hash_code() const;
	};

	inline constexpr ColorStyle::ColorStyle() :
		Color({ 0.5, 0.5, 0.5, 1.0 }),
		BackgroundColor({ 0.5, 0.5, 0.5, 1.0 }),
		AccentColor({ 0.5, 0.5, 0.5, 1.0 })
	{
	}

	inline constexpr ColorStyle::ColorStyle
	(
		Aux::Graphics::Colors::Colora color,
		Aux::Graphics::Colors::Colora backgroundColor,
		Aux::Graphics::Colors::Colora accentColor
	) :
		Color(color),
		BackgroundColor(backgroundColor),
		AccentColor(accentColor)
	{
	}

	inline bool ColorStyle::operator ==(const ColorStyle &rhs) const
	{
		return
			Color == rhs.Color and
			BackgroundColor == rhs.BackgroundColor and
			AccentColor == rhs.AccentColor;
	}

	inline bool ColorStyle::operator !=(const ColorStyle &rhs) const
	{
		return
			Color != rhs.Color or
			BackgroundColor != rhs.BackgroundColor or
			AccentColor != rhs.AccentColor;
	}

	inline size_t ColorStyle::hash_code() const
	{
		return Utils::combined_hash(Color, BackgroundColor, AccentColor);
	}
}

namespace std
{
	template <>
	struct hash<Unicorn::Xr::Styling::ColorStyle>
	{
		inline size_t operator ()(const Unicorn::Xr::Styling::ColorStyle &obj)
		{
			return obj.hash_code();
		}
	};
}

#endif
