#ifndef Unicorn_Xr_detail_Fonts_Glyph_hpp
#define Unicorn_Xr_detail_Fonts_Glyph_hpp

#include <cstdint>

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

#include "Rectangle.hpp"

namespace Unicorn::Xr::detail::Fonts
{
	struct Glyph
	{
		using Length = boost::units::quantity<boost::units::si::length>;

		uint32_t Index;
		boost::qvm::vec<Length, 2> Size;
		boost::qvm::vec<Length, 2> HorizontalOffset;
		Rectangle<double> TextureCoordinates;

		constexpr bool GetIsVisible() const;
		Rectangle<Length> GetHorizontalBoundingBox() const;
	};

	inline constexpr  bool Glyph::GetIsVisible() const
	{
		return Index != 0;
	}

	inline Rectangle<Glyph::Length> Glyph::GetHorizontalBoundingBox() const
	{
		Rectangle<Glyph::Length> boundingBox;

		boundingBox.Left = X(HorizontalOffset);
		boundingBox.Top = Y(HorizontalOffset);
		boundingBox.Right = boundingBox.Left + X(Size);
		boundingBox.Bottom = boundingBox.Top - Y(Size);

		return boundingBox;
	}
}

#endif
