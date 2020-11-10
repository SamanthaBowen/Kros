#ifndef Unicorn_Aux_Graphics_Colors_Illuminants_hpp
#define Unicorn_Aux_Graphics_Colors_Illuminants_hpp

#include "CiexyY.hpp"

namespace Unicorn::Aux::Graphics::Colors
{
	/*
		Uses standards from
		http://www.color.org/ICC1V42.pdf
		https://www.w3.org/Graphics/Color/sRGB.html
	*/

	namespace Illuminants
	{
		/*!
			\brief CIE Standard Illuminant D50
		*/
		constexpr CieXYZ D50 {0.9642, 1.0, 0.8249};

		/*!
			\brief CIE Standard Illuminant D65
		*/
		constexpr CieXYZ D65 {0.9505, 1.0, 1.0890};
	};
}

#endif
