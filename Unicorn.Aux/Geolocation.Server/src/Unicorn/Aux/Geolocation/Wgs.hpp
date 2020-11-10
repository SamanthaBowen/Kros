#ifndef Unicorn_Aux_Geolocation_Wgs_hpp
#define Unicorn_Aux_Geolocation_Wgs_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/angle/degrees.hpp>

namespace Unicorn::Aux::Geolocation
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

		/*!
			\brief Construct with uninitialized values.
		*/
		constexpr Wgs();

		constexpr Wgs(const Wgs &obj);

		/*!
			\brief Construct with given latitude and longitude with zero altitude.

			Zero altitude is roughly sea level.
		*/
		constexpr Wgs(Angle latitude, Angle longitude);

		constexpr Wgs(Angle latitude, Angle longitude, Length altitude);

		operator Ecef() const;

		constexpr double GetLatitudeInDegrees() const
		{
			return Latitude / boost::units::degree::degree;
		}

		constexpr double GetLongitudeInDegrees() const
		{
			return Longitude / boost::units::degree::degree;
		}

		constexpr double GetAltitudeInMeters() const
		{
			return Altitude / boost::units::si::meter;
		}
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
