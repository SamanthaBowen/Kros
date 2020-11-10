#ifndef Unicorn_Aux_Graphics_Colors_CiexyY_hpp
#define Unicorn_Aux_Graphics_Colors_CiexyY_hpp

namespace Unicorn::Aux::Graphics::Colors
{
	struct CieXYZ;

	/*!
		\brief Represents a color space independent color encoded as CIE 1931 xyY.
	*/
	struct CiexyY
	{
		union
		{
			float xyY[3];
			struct
			{
				float x;
				float y;
				float Y;
			};
		};

		constexpr CiexyY(float x, float y, float Y) :
			x(x),
			y(y),
			Y(Y)
		{
		}

		constexpr CiexyY(const CieXYZ &other);

		constexpr operator CieXYZ() const;
	};
}

#include "CieXYZ.hpp"
#include "detail/xyY_XYZ.hpp"

#endif
