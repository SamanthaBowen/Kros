#include "euler_angle.hpp"

#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/quat_operations.hpp>

using namespace std;

using namespace boost::qvm;
using namespace boost::units::si;

using namespace Unicorn::Utils::Math;

/*
	Uses mathematical ideas from
	https://en.wikipedia.org/wiki/Conversion_between_quaternions_and_Euler_angles
*/

euler_angle::euler_angle(const quat<double> &q)
{
	const auto s = S(q);
	const auto x = X(q);
	const auto y = Y(q);
	const auto z = Z(q);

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

euler_angle::operator quat<double>() const
{
	return
		quat<double>(roty_quat(double(Yaw / radians))) *
		quat<double>(rotx_quat(double(Pitch / radians))) *
		quat<double>(rotz_quat(double(Roll / radians)));
}
