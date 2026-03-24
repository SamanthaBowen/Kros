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

#include "euler_angle.hpp"

#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/quat_operations.hpp>

using namespace std;

using namespace boost::qvm;
using namespace boost::units::si;

using namespace Kros::Utils::Math;

/*
	Uses mathematical ideas from
	https://en.wikipedia.org/wiki/Conversion_between_quaternions_and_Euler_angles
*/

euler_angle::euler_angle(quat<double> q)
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
