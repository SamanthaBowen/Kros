#include "Ecef.hpp"
#include "Wgs.hpp"

#include "detail/EthzAslCode.hpp"

using namespace std;
using namespace boost::units::degree;
using namespace boost::units::si;
using namespace Unicorn::Aux::Geolocation;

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
		GetLatitudeInDegrees(),
		GetLongitudeInDegrees(),
		GetAltitudeInMeters(),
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
		GetXInMeters(),
		GetYInMeters(),
		GetZInMeters(),
		&lat, &lon, &alt
	);

	wgs.Latitude = lat * degrees;
	wgs.Longitude = lon * degrees;
	wgs.Altitude = alt * meters;

	return wgs;
}
