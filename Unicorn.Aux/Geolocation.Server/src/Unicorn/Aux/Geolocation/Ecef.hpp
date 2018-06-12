#ifndef Unicorn_Aux_Geolocation_Ecef_hpp
#define Unicorn_Aux_Geolocation_Ecef_hpp

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	struct Wgs;

	struct Ecef
	{
		using Length = boost::units::quantity<boost::units::si::length>;

		Length X;
		Length Y;
		Length Z;

		constexpr Ecef();
		constexpr Ecef(Length x, Length y, Length z);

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

		constexpr double GetXInKilometers() const
		{
			return X / (1000 * boost::units::si::meter);
		}

		constexpr double GetYInKilometers() const
		{
			return Y / (1000 * boost::units::si::meter);
		}

		constexpr double GetZInKilometers() const
		{
			return Z / (1000 * boost::units::si::meter);
		}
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
}
}

#endif
