#ifndef Unicorn_Xr_Styling_Groups_ColorStyle_hpp
#define Unicorn_Xr_Styling_Groups_ColorStyle_hpp

#include <Unicorn/Utils/Hash/hash.hpp>
#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include "../ColoraSpec.hpp"

namespace Unicorn::Xr::Styling
{
	struct ColorStyle
	{
		Aux::Graphics::Colors::Colora Color;			//!< The foreground color.
		Aux::Graphics::Colors::Colora BackgroundColor;
		Aux::Graphics::Colors::Colora AccentColor;

		size_t hash_code() const;
	};

	struct ColorStyleSpec
	{
		ColoraSpec Color;
		ColoraSpec BackgroundColor;
		ColoraSpec AccentColor;

		constexpr ColorStyleSpec();
		constexpr ColorStyleSpec(const ColoraSpec &color);
		constexpr ColorStyleSpec(const ColoraSpec &color, const ColoraSpec &backgroundColor);
		constexpr ColorStyleSpec(const ColoraSpec &color, const ColoraSpec &backgroundColor, const ColoraSpec &accentColor);
		constexpr ColorStyleSpec(const ColorStyle &other);

		constexpr explicit operator ColorStyle() const;

		/* TODO: 
		bool operator ==(const ColorStyle &rhs) const;
		bool operator !=(const ColorStyle &rhs) const;
		*/

		constexpr bool GetIsDefault() const;
		constexpr bool GetIsFullySpecified() const;
		constexpr ColorStyleSpec Cascade(const ColorStyleSpec &upper) const;
		ColorStyle Compute(std::optional<std::reference_wrapper<const ColorStyle>> parent) const;
	};

	inline size_t ColorStyle::hash_code() const
	{
		return Utils::combined_hash(Color, BackgroundColor, AccentColor);
	}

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

	inline constexpr ColorStyleSpec::ColorStyleSpec(const ColoraSpec &color, const ColoraSpec &backgroundColor, const ColoraSpec &accentColor) :
		Color(color),
		BackgroundColor(backgroundColor),
		AccentColor(accentColor)
	{
	}

	inline constexpr ColorStyleSpec::ColorStyleSpec(const ColorStyle &other) :
		Color(other.Color),
		BackgroundColor(other.BackgroundColor),
		AccentColor(other.AccentColor)
	{
	}

	inline constexpr ColorStyleSpec::operator ColorStyle() const
	{
		return
			ColorStyle
			{
				Aux::Graphics::Colors::Colora(Color),
				Aux::Graphics::Colors::Colora(BackgroundColor),
				Aux::Graphics::Colors::Colora(AccentColor)
			};
	}

	inline constexpr bool ColorStyleSpec::GetIsDefault() const
	{
		return
			(Color == ColoraSpec::Unspecified) and
			(BackgroundColor == ColoraSpec::Unspecified) and
			(AccentColor == ColoraSpec::Unspecified);
	}

	inline constexpr bool ColorStyleSpec::GetIsFullySpecified() const
	{
		return
			Color.GetIsFullySpecified() and
			BackgroundColor.GetIsFullySpecified() and
			AccentColor.GetIsFullySpecified();
	}

	inline constexpr ColorStyleSpec ColorStyleSpec::Cascade(const ColorStyleSpec &upper) const
	{
		return
			ColorStyleSpec
			{
				Color.Cascade(upper.Color),
				BackgroundColor.Cascade(upper.BackgroundColor),
				AccentColor.Cascade(upper.AccentColor)
			};
	}

	inline ColorStyle ColorStyleSpec::Compute(std::optional<std::reference_wrapper<const ColorStyle>> parent) const
	{
		return
			ColorStyle
			{
				Color.Compute(parent, parent ? parent->get().Color : std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>>(std::nullopt)),
				BackgroundColor.Compute(parent, parent ? parent->get().BackgroundColor : std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>>(std::nullopt)),
				AccentColor.Compute(parent, parent ? parent->get().AccentColor : std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>>(std::nullopt))
			};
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
