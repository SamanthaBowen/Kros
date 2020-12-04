#ifndef Unicorn_Aux_Geolocation_ApproximateLocation_hpp
#define Unicorn_Aux_Geolocation_ApproximateLocation_hpp

#include <optional>
#include <boost/qvm/mat_operations.hpp>

#include "ApproximateEcef.hpp"
#include "Location.hpp"

namespace Unicorn::Aux::Geolocation
{
	class ApproximateLocation
	{
		public:
			using Angle = boost::units::quantity<boost::units::degree::plane_angle>;
			using Length = boost::units::quantity<boost::units::si::length>;

			ApproximateLocation(const ApproximateEcef &ecef);
			explicit ApproximateLocation(const Location &exactLocation);

			operator ApproximateEcef() const;
			explicit operator Location() const;

			const Angle &GetLatitude() const;	//!< Get the WGS Latitude of the mean.
			const Angle &GetLongitude() const;	//!< Get the WGS Longitude of the mean.
			const Length &GetAltitude() const;	//!< Get the WGS Altitude of the mean.

			const Length &GetX() const;			//!< Get the ECEF X coordinate of the mean.
			const Length &GetY() const;			//!< Get the ECEF Y coordinate of the mean.
			const Length &GetZ() const;			//!< Get the ECEF Z coordinate of the mean.

			double GetLatitudeInDegrees() const;
			double GetLongitudeInDegrees() const;
			double GetAltitudeInMeters() const;

			double GetXInMeters() const;
			double GetYInMeters() const;
			double GetZInMeters() const;

			// TODO: Error, Deviation, or whatever Geolocation APIs call it.
			Length GetEastWestError() const;
			Length GetNorthSouthError() const;
			Length GetAltitudeError() const;
		private:
			struct Error
			{
				Length East;
				Length North;
				Length Altitude;
			};

			ApproximateEcef mEcef;
			mutable std::optional<Wgs> mMeanWgsCache;
			mutable std::optional<Error> mErrorCache;

			const Wgs &GetMeanWgs() const;
			const Error &GetError() const;
	};

	inline ApproximateLocation::ApproximateLocation(const ApproximateEcef &ecef) :
		mEcef(ecef)
	{
	}

	inline ApproximateLocation::ApproximateLocation(const Location &exactLocation) :
		mEcef(Ecef(exactLocation), boost::qvm::zero_mat<double, 3, 3>())
	{
	}

	inline ApproximateLocation::operator ApproximateEcef() const
	{
		return mEcef;
	}

	inline ApproximateLocation::operator Location() const
	{
		return Location(mEcef.mean());
	}

	inline double ApproximateLocation::GetLatitudeInDegrees() const
	{
		return GetLatitude() / boost::units::degree::degrees;
	}

	inline double ApproximateLocation::GetLongitudeInDegrees() const
	{
		return GetLongitude() / boost::units::degree::degrees;
	}

	inline double ApproximateLocation::GetAltitudeInMeters() const
	{
		return GetAltitude() / boost::units::si::meters;
	}

	inline double ApproximateLocation::GetXInMeters() const
	{
		return GetX() / boost::units::si::meters;
	}

	inline double ApproximateLocation::GetYInMeters() const
	{
		return GetY() / boost::units::si::meters;
	}

	inline double ApproximateLocation::GetZInMeters() const
	{
		return GetZ() / boost::units::si::meters;
	}
}

#endif
