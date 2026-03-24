/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Aux_Geolocation_Ecef_hpp
#define Kros_Aux_Geolocation_Ecef_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Kros::Aux::Geolocation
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
