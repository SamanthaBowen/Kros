#ifndef Unicorn_Xr_detail_Fonts_Glyph_hpp
#define Unicorn_Xr_detail_Fonts_Glyph_hpp

#include <cstdint>

#include <boost/qvm/vec.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

#include "Rectangle.hpp"

namespace Unicorn::Xr::detail::Fonts
{
	struct Glyph
	{
		uint32_t Index;
		boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 2> Size;
		Rectangle<double> TextureCoordinates;

		bool GetIsVisible() const;
	};

	inline bool Glyph::GetIsVisible() const
	{
		return Index != 0;
	}
}

#endif
