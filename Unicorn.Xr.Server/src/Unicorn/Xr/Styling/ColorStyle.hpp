#ifndef Unicorn_Xr_Styling_ColorStyle_hpp
#define Unicorn_Xr_Styling_ColorStyle_hpp

#include <Unicorn/Aux/Graphics/Colors/Color.hpp>

#include "ColoraSpec.hpp"

namespace Unicorn::Xr::Styling
{
	struct ColorStyle
	{
		Aux::Graphics::Colors::Colora ForegroundColor;
		Aux::Graphics::Colors::Colora BackgroundColor;
	};

	struct ColorStyleSpec
	{
		ColoraSpec ForegroundColor;
		ColoraSpec BackgroundColor;
		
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
	
	inline constexpr ColorStyleSpec::operator ColorStyle() const
	{
		return
			ColorStyle
			{
				Aux::Graphics::Colors::Colora(ForegroundColor),
				Aux::Graphics::Colors::Colora(BackgroundColor)
			};
	}
	
	inline constexpr bool ColorStyleSpec::GetIsDefault() const
	{
		return
			(ForegroundColor == ColoraSpec::Unspecified) and
			(BackgroundColor == ColoraSpec::Unspecified);
	}
	
	inline constexpr bool ColorStyleSpec::GetIsFullySpecified() const
	{
		return
			ForegroundColor.GetIsFullySpecified() and
			BackgroundColor.GetIsFullySpecified();
	}
	
	inline constexpr ColorStyleSpec ColorStyleSpec::Cascade(const ColorStyleSpec &upper) const
	{
		return
			ColorStyleSpec
			{
				ForegroundColor.Cascade(upper.ForegroundColor),
				BackgroundColor.Cascade(upper.BackgroundColor)
			};
	}
	
	inline ColorStyle ColorStyleSpec::Compute(std::optional<std::reference_wrapper<const ColorStyle>> parent) const
	{
		return
			ColorStyle
			{
				ForegroundColor.Compute(std::nullopt, parent ? parent->get().ForegroundColor : std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>>(std::nullopt)),
				BackgroundColor.Compute(std::nullopt, parent ? parent->get().BackgroundColor : std::optional<std::reference_wrapper<const Aux::Graphics::Colors::Colora>>(std::nullopt))
			};
	}
}

#endif
