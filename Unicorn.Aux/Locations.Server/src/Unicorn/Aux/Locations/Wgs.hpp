#ifndef Unicorn_Aux_Locations_Wgs_hpp
#define Unicorn_Aux_Locations_Wgs_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>
#include <boost/units/systems/angle/degrees.hpp>

namespace Unicorn
{
namespace Aux
{
namespace Locations
{
	struct Ecef;

	// WGS 84
	struct Wgs
	{
		boost::units::quantity<boost::units::degree::plane_angle> Latitude;
		boost::units::quantity<boost::units::degree::plane_angle> Longitude;
		boost::units::quantity<boost::units::si::length> Altitude;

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
}
}
}

#endif
