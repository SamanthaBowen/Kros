#ifndef Unicorn_Aux_Geolocation_Ecef_hpp
#define Unicorn_Aux_Geolocation_Ecef_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Unicorn::Aux::Geolocation
{
	struct Wgs;

	//! \brief Represents a position in Earth's frame of reference in ECEF (Earth-Centered, Earth-Fixed) coordinates.
	struct Ecef
	{
		using Length = boost::units::quantity<boost::units::si::length>;

		Length X;	//!< Length along axis from center towards intersection between Equator and Prime Meridian.
		Length Y;	//!< Length along axis from center towards intersection between Equator and 90° east meridian.
		Length Z;	//!< Length along axis from center towards North Pole.

		//! \brief Construct with uninitialized values.
		constexpr Ecef();

		constexpr Ecef(Length x, Length y, Length z);

		//! \brief Implicit cast to WGS coordinates.
		operator Wgs() const;
	};

	inline constexpr Ecef::Ecef()
	{
	}

	inline constexpr Ecef::Ecef(Length x, Length y, Length z) :
		X(x),
		Y(y),
		Z(z)
	{
	}
}

#endif
