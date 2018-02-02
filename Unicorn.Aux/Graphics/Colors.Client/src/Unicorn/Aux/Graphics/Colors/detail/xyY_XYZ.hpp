#ifndef Unicorn_Aux_Graphics_Colors_detail_xyY_XYZ_hpp
#define Unicorn_Aux_Graphics_Colors_detail_xyY_XYZ_hpp

namespace Unicorn
{
namespace Aux
{
namespace Graphics
{
namespace Colors
{
	constexpr CiexyY::CiexyY(const CieXYZ &other) :
		x(other.X / (other.X + other.Y + other.Z)),
		y(other.Y / (other.X + other.Y + other.Z)),
		Y(other.Y)
	{
	}

	constexpr CiexyY::operator CieXYZ() const
	{
		return
			CieXYZ
			(
				(Y/y)*x,
				Y,
				(Y/y)*(1 - x - y)
			);
	}
}
}
}
}

#endif
