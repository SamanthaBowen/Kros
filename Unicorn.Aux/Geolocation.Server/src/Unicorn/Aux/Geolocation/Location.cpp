#include "Location.hpp"

using namespace std;
using namespace boost::units;
using namespace Unicorn::Aux::Geolocation;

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
