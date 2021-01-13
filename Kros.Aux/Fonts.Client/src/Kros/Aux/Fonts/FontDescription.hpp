#ifndef Unicorn_Aux_Fonts_FontDescription_hpp
#define Unicorn_Aux_Fonts_FontDescription_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

#include "FontFaceDescription.hpp"

namespace Unicorn::Aux::Fonts
{
	struct FontDescription
	{
		FontFaceDescription Face;

		//! \brief Font height for horizontal text (this is not the same as line height).
		boost::units::quantity<boost::units::si::length> Size;
	};
}

#endif
