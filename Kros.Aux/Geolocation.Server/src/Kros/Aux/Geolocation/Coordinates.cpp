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

#include "Ecef.hpp"
#include "Wgs.hpp"

#include "detail/EthzAslCode.hpp"

using namespace std;
using namespace boost::units::degree;
using namespace boost::units::si;
using namespace Kros::Aux::Geolocation;

int main(int agrc, char **argv)
{
	return 0;
}

Wgs::operator Ecef() const
{
	Ecef ecef;
	double x, y, z;

	WgsToEcef
	(
		Latitude / degrees,
		Longitude / degrees,
		Altitude / meters,
		&x, &y, &z
	);

	ecef.X = x * meters;
	ecef.Y = y * meters;
	ecef.Z = z * meters;

	return ecef;
}

Ecef::operator Wgs() const
{
	Wgs wgs;
	double lat, lon, alt;

	EcefToWgs
	(
		X / meters,
		Y / meters,
		Z / meters,
		&lat, &lon, &alt
	);

	wgs.Latitude = lat * degrees;
	wgs.Longitude = lon * degrees;
	wgs.Altitude = alt * meters;

	return wgs;
}
