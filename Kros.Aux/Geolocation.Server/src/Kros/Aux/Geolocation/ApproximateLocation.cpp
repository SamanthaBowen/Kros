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

#include "ApproximateLocation.hpp"

#include <boost/qvm/map_mat_mat.hpp>
#include <boost/qvm/map_mat_vec.hpp>
#include <boost/qvm/mat_access.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_operations.hpp>

#include "detail/WgsConstants.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Aux::Geolocation;
using namespace Kros::Aux::Geolocation::detail;

namespace
{
	vec<double, 3> proj(const vec<double, 3> v, const vec<double, 3> onto)
	{
		return dot(v, onto) * onto;
	}

	mat<double, 3, 3> GetRotationMatrix(const Ecef &ecef)
	{
		const vec<double, 3> xyz
		{
			ecef.X / si::meters,
			ecef.Y / si::meters,
			ecef.Z / si::meters
		};

		vec<double, 3> up = xyz;
		Z(up) *= WgsConstants::SemimajorAxis / WgsConstants::SemiminorAxis;
		normalize(up);

		// Could be at the north pole, but it doesn't matter.
		vec<double, 3> north = { 0, 0, 1 };
		north -= xyz;
		north = north - proj(up, north);

		// If we are along the polar axis, hardcode north as away from 0°N 0°E (null island).
		if (mag_sqr(north) == 0.0)
			north = { -1, 0, 0 };
		else
			normalize(north);

		// Since north and up are normalized, east should already be normalized.
		const vec<double, 3> east = cross(north, up);

		mat<double, 3, 3> m;

		col<0>(m) = east;
		col<1>(m) = north;
		col<2>(m) = up;

		return m;
	}
}

const Wgs &ApproximateLocation::GetMeanWgs() const
{
	if (!mMeanWgsCache)
		mMeanWgsCache = Wgs(mEcef.mean());

	return *mMeanWgsCache;
}

const ApproximateLocation::Error &ApproximateLocation::GetError() const
{
	if (!mErrorCache)
	{
		const auto roationMatrix = GetRotationMatrix(mEcef.mean());
		const auto neaVariance = roationMatrix * mEcef.variance() * transposed(roationMatrix);

		mErrorCache = Error();

		mErrorCache->East = sqrt(A00(neaVariance)) * si::meters;
		mErrorCache->North = sqrt(A11(neaVariance)) * si::meters;
		mErrorCache->Altitude = sqrt(A22(neaVariance)) * si::meters;
	}

	return *mErrorCache;
}

const quantity<degree::plane_angle> &ApproximateLocation::GetLatitude() const
{
	return GetMeanWgs().Latitude;
}

const quantity<degree::plane_angle> &ApproximateLocation::GetLongitude() const
{
	return GetMeanWgs().Longitude;
}

const quantity<si::length> &ApproximateLocation::GetAltitude() const
{
	return GetMeanWgs().Altitude;
}

const quantity<si::length> &ApproximateLocation::GetX() const
{
	return mEcef.mean().X;
}

const quantity<si::length> &ApproximateLocation::GetY() const
{
	return mEcef.mean().Y;
}

const quantity<si::length> &ApproximateLocation::GetZ() const
{
	return mEcef.mean().Z;
}

quantity<si::length> ApproximateLocation::GetNorthSouthError() const
{
	return GetError().North;
}

quantity<si::length> ApproximateLocation::GetEastWestError() const
{
	return GetError().East;
}

quantity<si::length> ApproximateLocation::GetAltitudeError() const
{
	return GetError().Altitude;
}
