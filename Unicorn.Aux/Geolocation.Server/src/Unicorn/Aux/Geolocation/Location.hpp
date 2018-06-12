#ifndef Unicorn_Aux_Geolocation_Location_hpp
#define Unicorn_Aux_Geolocation_Location_hpp

#include <optional>

#include "../Geolocation/Ecef.hpp"
#include "../Geolocation/Wgs.hpp"

namespace Unicorn
{
namespace Aux
{
namespace Geolocation
{
	class Location
	{
		public:
			using Angle = boost::units::quantity<boost::units::degree::plane_angle>;
			using Length = boost::units::quantity<boost::units::si::length>;

			// TODO: constexpr Location() = Meridian and Stuff.

			Location(const Ecef &ecef);
			Location(const Wgs &wgs);

			operator Ecef() const;
			operator Wgs() const;

			const Angle &GetLatitude() const;
			const Angle &GetLongitude() const;
			const Length &GetAltitude() const;

			const Length &GetX() const;
			const Length &GetY() const;
			const Length &GetZ() const;

			double GetLatitudeInDegrees() const;
			double GetLongitudeInDegrees() const;
			double GetAltitudeInMeters() const;

			double GetXInMeters() const;
			double GetYInMeters() const;
			double GetZInMeters() const;
		private:
			Ecef mEcef;
			mutable std::optional<Wgs> mWgsCache;
	};

	inline Location::operator Ecef() const
	{
		return mEcef;
	}

	inline Location::operator Wgs() const
	{
		if (!mWgsCache)
			mWgsCache = Wgs(mEcef);

		return *mWgsCache;
	}

	inline double Location::GetLatitudeInDegrees() const
	{
		return GetLatitude() / boost::units::degree::degrees;
	}

	inline double Location::GetLongitudeInDegrees() const
	{
		return GetLongitude() / boost::units::degree::degrees;
	}

	inline double Location::GetAltitudeInMeters() const
	{
		return GetAltitude() / boost::units::si::meters;
	}

	inline double Location::GetXInMeters() const
	{
		return GetX() / boost::units::si::meters;
	}

	inline double Location::GetYInMeters() const
	{
		return GetY() / boost::units::si::meters;
	}

	inline double Location::GetZInMeters() const
	{
		return GetZ() / boost::units::si::meters;
	}
}
}
}

#endif
