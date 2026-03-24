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

#ifndef Kros_Aux_Geolocation_Wgs_hpp
#define Kros_Aux_Geolocation_Wgs_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/angle/degrees.hpp>

namespace Kros::Aux::Geolocation
{
	struct Ecef;

	/*!
		\brief Represents a position in Earth's frame of reference in WGS 84 (World Geodetic System ) coordinates.

		This is the coordinate system used by the United States' GPS (Global Positioning System).
	*/
	struct Wgs
	{
		using Angle = boost::units::quantity<boost::units::degree::plane_angle>;
		using Length = boost::units::quantity<boost::units::si::length>;

		Angle Latitude;
		Angle Longitude;
		Length Altitude;

		//! \brief Construct with uninitialized values.
		constexpr Wgs();

		constexpr Wgs(const Wgs &obj);

		/*!
			\brief Construct with given latitude and longitude with zero altitude.

			Zero altitude is roughly sea level.
		*/
		constexpr Wgs(Angle latitude, Angle longitude);

		constexpr Wgs(Angle latitude, Angle longitude, Length altitude);

		operator Ecef() const;
	};

	inline constexpr Wgs::Wgs()
	{
	}

	inline constexpr Wgs::Wgs(const Wgs &obj) :
		Latitude(obj.Latitude),
		Longitude(obj.Longitude),
		Altitude(obj.Altitude)
	{
	}

	inline constexpr Wgs::Wgs(Angle latitude, Angle longitude) :
		Wgs(latitude, longitude, 0*boost::units::si::meters)
	{
	}

	inline constexpr Wgs::Wgs(Angle latitude, Angle longitude, Length altitude) :
		Latitude(latitude),
		Longitude(longitude),
		Altitude(altitude)
	{
	}
}

#endif
