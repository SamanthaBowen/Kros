#include "Status.hpp"

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/plane_angle.hpp>

#include "detail/WgsConstants.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;
using namespace boost::units::si;

using namespace Unicorn::Aux::Geolocation;
using namespace Unicorn::Aux::Geolocation::detail;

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
