#include <iostream>

#include <Unicorn/Aux/Geolocation/Ecef.hpp>
#include <Unicorn/Aux/Geolocation/Wgs.hpp>
#include <Unicorn/Aux/Geolocation/Orientation.hpp>

using namespace std;
using namespace boost::units;
using namespace Unicorn::Aux::Geolocation;

int main()
{
	//constexpr auto kilometer = 1000.0 * si::meter;

	// Top of the Statue of Liberty
	// https://en.wikipedia.org/wiki/Statue_of_Liberty
	Wgs wgs(40.689167 * degree::degrees, -74.044444 * degree::degrees, 46 * si::meters);
	Ecef ecef(wgs);
	//Ecef ecef(1331.355 * kilometer, -4656.618 * kilometer, 4136.341 * kilometer);
	//Wgs wgs(ecef);

	cout << "WGS: "
		<< wgs.GetLatitudeInDegrees() << "° "
		<< wgs.GetLongitudeInDegrees() << "° "
		<< wgs.GetAltitudeInMeters() << "m"
		<< endl;

	cout << "ECEF: "
		<< ecef.GetXInKilometers() << "km "
		<< ecef.GetYInKilometers() << "km "
		<< ecef.GetZInKilometers() << "km "
		<< endl;

	Orientation orientation(90 * degree::degrees);

	cout << "Heading: " << orientation.GetHeadingInDegrees() << "°" << endl;

	return 0;
}
