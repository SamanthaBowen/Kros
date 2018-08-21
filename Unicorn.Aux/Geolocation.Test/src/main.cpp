#include <iostream>

#include <Unicorn/Aux/Geolocation/Ecef.hpp>
#include <Unicorn/Aux/Geolocation/Wgs.hpp>
#include <Unicorn/Aux/Geolocation/Orientation.hpp>
#include <Unicorn/Aux/Geolocation/Status.hpp>

using namespace std;
using namespace boost::units;
using namespace boost::qvm;
using namespace Unicorn::Aux::Geolocation;

int main()
{
	constexpr auto kilometer = 1000.0 * si::meter;

	// Top of the Statue of Liberty
	// https://en.wikipedia.org/wiki/Statue_of_Liberty
	Wgs wgs(40.689167 * degree::degrees, -74.044444 * degree::degrees, 46 * si::meters);
	//Ecef ecef(wgs);
	//Ecef ecef(1331.355 * kilometer, -4656.618 * kilometer, 4136.341 * kilometer);
	//Wgs wgs(ecef);
	/*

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
	*/

	/*
	const Orientation orientation
	(
		quat<double>
		(
			Orientation
			(
				90 * degree::degrees,
				45 * degree::degrees,
				10 * degree::degrees
			)
		)
	);
	*/
	/*
	const Orientation orientation
	(
		roty_quat(-90 * (M_PI/180)) *
		rotx_quat(45 * (M_PI/180)) *
		rotz_quat(-10 * (M_PI/180))
	);*/

	Status status0(wgs);

	cout << "Status 0" << endl;
	cout << "\t" "Heading: " << status0.GetOrientation().GetHeadingInDegrees() << "°" << endl;
	cout << "\t" "Pitch: " << status0.GetOrientation().GetPitchInDegrees() << "°" << endl;
	cout << "\t" "Roll: " << status0.GetOrientation().GetRollInDegrees() << "°" << endl;

	auto status1 = (Status)Pose(status0).OffsetBy(Pose());
	auto status2 = (Status)Pose(status0).OffsetBy(Pose(1 * si::meters, 1 * si::meters, 1 * si::meters));

	cout << "Status 1" << endl;
	cout << "\t" "Heading: " << status1.GetOrientation().GetHeadingInDegrees() << "°" << endl;
	cout << "\t" "Pitch: " << status1.GetOrientation().GetPitchInDegrees() << "°" << endl;
	cout << "\t" "Roll: " << status1.GetOrientation().GetRollInDegrees() << "°" << endl;

	cout << "Status 2" << endl;
	cout << "\t" "Heading: " << status2.GetOrientation().GetHeadingInDegrees() << "°" << endl;
	cout << "\t" "Pitch: " << status2.GetOrientation().GetPitchInDegrees() << "°" << endl;
	cout << "\t" "Roll: " << status2.GetOrientation().GetRollInDegrees() << "°" << endl;

	return 0;
}
