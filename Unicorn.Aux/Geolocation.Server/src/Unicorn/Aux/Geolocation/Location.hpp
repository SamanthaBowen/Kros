#ifndef Unicorn_Aux_Geolocation_Location_hpp
#define Unicorn_Aux_Geolocation_Location_hpp

#include <optional>
#include <boost/qvm/vec.hpp>

#include "Ecef.hpp"
#include "Wgs.hpp"

namespace Unicorn::Aux::Geolocation
{
	class Location
	{
		public:
			using Angle = boost::units::quantity<boost::units::degree::plane_angle>;
			using Length = boost::units::quantity<boost::units::si::length>;

			// TODO: constexpr Location() = Center of Earth or Null Island? Though we don't want to contribute to the Null Island problem.

			explicit Location(const boost::qvm::vec<Length, 3> &ecef);
			Location(const Ecef &ecef);
			Location(const Wgs &wgs);
			Location(Angle latitude, Angle longitude, Length altitude);

			operator Ecef() const;
			operator Wgs() const;

			const Angle &GetLatitude() const;
			const Angle &GetLongitude() const;
			const Length &GetAltitude() const;

			boost::qvm::vec<Length, 3> GetXYZ() const;
			boost::qvm::vec<double, 3> GetXYZInMeters() const;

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

	inline Location::Location(Angle latitude, Angle longitude, Length altitude) :
		Location(Wgs(latitude, longitude, altitude))
	{
	}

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

	inline boost::qvm::vec<Location::Length, 3> Location::GetXYZ() const
	{
		return { GetX(), GetY(), GetZ() };
	}

	inline boost::qvm::vec<double, 3> Location::GetXYZInMeters() const
	{
		return { GetXInMeters(), GetYInMeters(), GetZInMeters() };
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

#endif
