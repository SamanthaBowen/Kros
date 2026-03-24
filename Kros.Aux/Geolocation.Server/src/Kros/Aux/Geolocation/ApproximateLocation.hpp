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

#ifndef Kros_Aux_Geolocation_ApproximateLocation_hpp
#define Kros_Aux_Geolocation_ApproximateLocation_hpp

#include <optional>
#include <boost/qvm/mat_operations.hpp>

#include "ApproximateEcef.hpp"
#include "Location.hpp"

namespace Kros::Aux::Geolocation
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
}

#endif
