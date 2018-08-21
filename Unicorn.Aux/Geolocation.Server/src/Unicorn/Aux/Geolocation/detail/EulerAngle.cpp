#include "EulerAngle.hpp"

#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/quat_operations.hpp>

using namespace std;

using namespace boost::units::si;
using namespace boost::qvm;

using namespace Unicorn::Aux::Geolocation::detail;

// https://en.wikipedia.org/wiki/Conversion_between_quaternions_and_Euler_angles

EulerAngle::EulerAngle(const quat<double> &quat)
{
	const auto s = S(quat);
	const auto x = X(quat);
	const auto y = Y(quat);
	const auto z = Z(quat);

	/*
	Yaw = asin(2*(s*y - z*x)) * radians;

	Pitch =
		atan2
		(
			2*(s*x + y*z),
			1 - 2*(x*x + y*y)
		) * radians;

	Roll =
		atan2
		(
			2*(s*z + x*y),
			1 - 2*(y*y + z*z)
		) * radians;
	*/

	Roll =
		atan2
		(
			2*(s*z + x*y),
			1 - 2*(z*z + x*x)
		) * radians;

	Pitch = asin(2*(s*x - y*z)) * radians;

	Yaw =
		atan2
		(
			2*(s*y + z*x),
			1 - 2*(x*x + y*y)
		) * radians;
}

EulerAngle::operator quat<double>() const
{
	return
		quat<double>(roty_quat(double(Yaw / radians))) *
		quat<double>(rotx_quat(double(Pitch / radians))) *
		quat<double>(rotz_quat(double(Roll / radians)));
}
