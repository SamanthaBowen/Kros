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

#include "Status.hpp"

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

#include "detail/WgsConstants.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;
using namespace boost::units::si;

using namespace Kros::Aux::Geolocation;
using namespace Kros::Aux::Geolocation::detail;

namespace
{
	constexpr double pi = M_PI;

	quat<double> GetZeroNorthQuat()
	{
		// TODO: Confirm math?
		return
			rotz_quat(pi/2) *
			rotx_quat(pi);
	}

	/*
		Uses mathematical ideas from
		https://math.stackexchange.com/questions/175191/normal-to-ellipse-and-angle-at-major-axis
	*/

	quat<double> GetLocalQuat(const Wgs &wgs)
	{
		constexpr auto aOverBSq =
			(WgsConstants::SemimajorAxis * WgsConstants::SemimajorAxis) /
			(WgsConstants::SemiminorAxis * WgsConstants::SemiminorAxis);

		const double lon = quantity<si::plane_angle>(wgs.Longitude) / radians;
		const double lat = quantity<si::plane_angle>(wgs.Latitude) / radians;

		// TODO: Confirm math.
		return
			rotz_quat(atan(aOverBSq * tan(lon))) *
			roty_quat(-atan(aOverBSq * tan(lat)));
	}
}

Status::Status(const Location &location, const CompassOrientation &compassOrientation) :
	mPose(location.GetXYZ(), GetLocalQuat(location) * GetZeroNorthQuat() * compassOrientation.GetQuaternion())
{
}

CompassOrientation Status::GetCompassOrientation() const
{
	// TODO: Confirm math.
	return
		CompassOrientation
		(
			inverse(GetLocalQuat(GetLocation()) * GetZeroNorthQuat()) *
			mPose.Orientation
		);
}
