#ifndef Unicorn_Aux_Locations_Ecef_hpp
#define Unicorn_Aux_Locations_Ecef_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Unicorn
{
namespace Aux
{
namespace Locations
{
	struct Wgs;

	struct Ecef
	{
		boost::units::quantity<boost::units::si::length> X;
		boost::units::quantity<boost::units::si::length> Y;
		boost::units::quantity<boost::units::si::length> Z;

		operator Wgs() const;

		constexpr double GetXInMeters() const
		{
			return X / boost::units::si::meter;
		}

		constexpr double GetYInMeters() const
		{
			return Y / boost::units::si::meter;
		}

		constexpr double GetZInMeters() const
		{
			return Z / boost::units::si::meter;
		}
	};
}
}
}

#endif
