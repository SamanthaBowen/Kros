#include "CarouselTrack.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>
#include <Unicorn/Xr/detail/Parts/Cube.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Reference;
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

CarouselTrack::CarouselTrack(AxisPlane axisPlane, Length radius, size_t segmentCount) :
	mPlane(axisPlane),
	mRadius(radius)
{
	mSegments.reserve(segmentCount);

	vec<Length, 3> previousPos = { 0, 0, -radius };

	const auto segmentAngle = tau/segmentCount;
	double nextAngle = segmentAngle;

	for (size_t i = 0; i < segmentCount; ++i)
	{
		vec<Length, 3> nextPos;

		switch (mPlane)
		{
			case AxisPlane::XZ:
				nextPos = { -sin(nextAngle) * radius, Length::from_value(0), -cos(nextAngle) * radius };
				break;
			case AxisPlane::YZ:
				nextPos = { Length::from_value(0), sin(nextAngle) * radius, -cos(nextAngle) * radius };
				break;
		}

		{
			const vec<Length, 3> midPos = (previousPos + nextPos) / 2;
			const auto displacement = nextPos - previousPos;
			const auto len = mag(displacement);
			auto segment = make_unique<Cube>(vec<Length, 3> { len, 0.125*cm, 0.125*cm });
			segment->SetPose(midPos, GetQuatTowards(displacement));
			
			mSegments.push_back(AddChildUnowned(move(segment)));
		}

		previousPos = nextPos;
		nextAngle += segmentAngle;
	}
}

CarouselTrack::~CarouselTrack()
{
}
