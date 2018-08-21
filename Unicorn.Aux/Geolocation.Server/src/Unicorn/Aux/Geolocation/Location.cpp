#include "Location.hpp"

#include <boost/qvm/vec_access.hpp>

using namespace std;
using namespace boost::units;
using namespace boost::qvm;
using namespace Unicorn::Aux::Geolocation;

Location::Location(const vec<Length, 3> &ecef) :
	mEcef(X(ecef), Y(ecef), Z(ecef))
{
}

Location::Location(const Ecef &ecef) :
	mEcef(ecef)
{
}

Location::Location(const Wgs &wgs) :
	mEcef(wgs),
	mWgsCache(wgs)
{
}

const quantity<degree::plane_angle> &Location::GetLatitude() const
{
	if (!mWgsCache)
		mWgsCache = Wgs(mEcef);

	return mWgsCache->Latitude;
}

const quantity<degree::plane_angle> &Location::GetLongitude() const
{
	if (!mWgsCache)
		mWgsCache = Wgs(mEcef);

	return mWgsCache->Longitude;
}

const quantity<si::length> &Location::GetAltitude() const
{
	if (!mWgsCache)
		mWgsCache = Wgs(mEcef);

	return mWgsCache->Altitude;
}

const quantity<si::length> &Location::GetX() const
{
	return mEcef.X;
}

const quantity<si::length> &Location::GetY() const
{
	return mEcef.Y;
}

const quantity<si::length> &Location::GetZ() const
{
	return mEcef.Z;
}
