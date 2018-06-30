#include "ApproximateLocation.hpp"

#include <boost/qvm/map_mat_mat.hpp>
#include <boost/qvm/mat_access.hpp>

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Aux::Geolocation;

namespace
{
	mat<double, 3, 3> GetRotationMatrix(const Ecef &ecef)
	{
		// TODO: Implement.
		static_assert(false, "This needs to be implemented.");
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

		// TODO: Can we just use the diagonals for this information?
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
