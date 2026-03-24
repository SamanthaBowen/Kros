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

#include "Location.hpp"

#include <boost/qvm/vec_access.hpp>

using namespace std;
using namespace boost::units;
using namespace boost::qvm;
using namespace Kros::Aux::Geolocation;

Location::Location(vec<Length, 3> ecef) :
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
