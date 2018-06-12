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

	Roll =
		atan2
		(
			2*(s*x + y*z),
			1 - 2*(x*x + y*y)
		) * radians;

	Pitch = asin(2*(s*y - z*x)) * radians;

	Yaw =
		atan2
		(
			2*(s*z + x*y),
			1 - 2*(y*y + z*z)
		) * radians;
}

EulerAngle::operator quat<double>() const
{
	return
		quat<double>(rotz_quat(double(Yaw / radians))) *
		quat<double>(roty_quat(double(Pitch / radians))) *
		quat<double>(rotx_quat(double(Roll / radians)));
}
