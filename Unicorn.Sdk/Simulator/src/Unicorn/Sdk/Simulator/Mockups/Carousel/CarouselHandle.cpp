#include "CarouselHandle.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>
#include <Unicorn/Xr/detail/Parts/Cube.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace boost::units::si;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Sdk::Simulator::Mockups::Carousel;

namespace
{
	quat<double> GetQuatTowards(const vec<double, 3> &direction)
	{
		if (mag_sqr(direction) == 0)
			return identity_quat<double>();
		else
		{
			const auto dirNormalized = normalized(direction);

			quat<double> orientation;

			const auto &crossed = cross(vec<double, 3>{ 1, 0, 0 }, dirNormalized);
			X(orientation) = X(crossed);
			Y(orientation) = Y(crossed);
			Z(orientation) = Z(crossed);
			S(orientation) = sqrt(mag_sqr(dirNormalized)) + X(dirNormalized);

			normalize(orientation);
			return orientation;
		}
	}

	quat<double> GetQuatTowards(const vec<Length, 3> &direction)
	{
		return GetQuatTowards(vec<double, 3>(direction / si::meters));
	}
}

CarouselHandle::CarouselHandle(Length radius, quantity<plane_angle> arc, size_t segmentCount)
{
	const auto segmentAngle = arc.value()/segmentCount;
	double nextAngle = -arc.value()/2;

	const vec<Length, 3> centeringOffset = { Length::from_value(0), Length::from_value(0), radius };

	vec<Length, 3> previousPosXZ = { -sin(nextAngle) * radius, Length::from_value(0), -cos(nextAngle) * radius };
	vec<Length, 3> previousPosYZ = { Length::from_value(0), sin(nextAngle) * radius, -cos(nextAngle) * radius };

	nextAngle += segmentAngle;

	for (size_t i = 0; i < segmentCount; ++i)
	{
		vec<Length, 3> nextPosXZ = { -sin(nextAngle) * radius, Length::from_value(0), -cos(nextAngle) * radius };
		vec<Length, 3> nextPosYZ = { Length::from_value(0), sin(nextAngle) * radius, -cos(nextAngle) * radius };

		{
			const vec<Length, 3> midPos = (previousPosXZ + nextPosXZ) / 2;
			const auto displacement = nextPosXZ - previousPosXZ;
			const auto len = mag(displacement);
			auto segment = make_unique<Cube>(vec<Length, 3> { len, 2*cm, 2*cm });
			segment->SetPose(midPos + centeringOffset, GetQuatTowards(displacement));

			mSegmentsXZ.push_back(AddChildUnowned(move(segment)));
		}

		{
			const vec<Length, 3> midPos = (previousPosYZ + nextPosYZ) / 2;
			const auto displacement = nextPosYZ - previousPosYZ;
			const auto len = mag(displacement);
			auto segment = make_unique<Cube>(vec<Length, 3> { len, 2*cm, 2*cm });
			segment->SetPose(midPos + centeringOffset, GetQuatTowards(displacement));

			mSegmentsYZ.push_back(AddChildUnowned(move(segment)));
		}

		previousPosXZ = nextPosXZ;
		previousPosYZ = nextPosYZ;
		nextAngle += segmentAngle;
	}
}

CarouselHandle::~CarouselHandle()
{
}

bool CarouselHandle::GetGrabTargetable() const
{
	return true;
}

void CarouselHandle::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	for (const auto &segment : mSegmentsXZ)
		segment->SetMaterial(newStyle.Model.Material);

	for (const auto &segment : mSegmentsYZ)
		segment->SetMaterial(newStyle.Model.Material);
}

void CarouselHandle::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	// TODO: mGrabMovedConnection =
}

void CarouselHandle::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	// TODO: mGrabMovedConnection.reset();
}

void CarouselHandle::HandleGrabMoved(const shared_ptr<Grab> &grab, const Pose &offset)
{
}
