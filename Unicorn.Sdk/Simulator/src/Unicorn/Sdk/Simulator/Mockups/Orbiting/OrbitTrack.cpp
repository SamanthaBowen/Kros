#include "OrbitTrack.hpp"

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
using namespace Unicorn::Sdk::Simulator::Mockups::Orbiting;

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

OrbitTrack::OrbitTrack(AxisPlane axisPlane, Length radius, size_t segmentCount) :
	OrbitTrack(axisPlane, radius, Length::from_value(0), segmentCount)
{
}

OrbitTrack::OrbitTrack(AxisPlane axisPlane, Length radius, Length offset, size_t segmentCount) :
	mPlane(axisPlane),
	mOffset(offset)
{
	mSegments.reserve(segmentCount);

	for (size_t i = 0; i < segmentCount; ++i)
		mSegments.push_back(AddChildUnowned(make_unique<Cube>()));

	SetRadius(radius);
}

OrbitTrack::~OrbitTrack()
{
}

Length OrbitTrack::GetThickness() const
{
	return 0.125*cm;
}

void OrbitTrack::SetRadius(Length radius)
{
	vec<Length, 3> offset;
	
	switch (mPlane)
	{
		case AxisPlane::XZ:
			offset = { Length::from_value(0), mOffset, Length::from_value(0) };
			break;
		case AxisPlane::YZ:
			offset = { mOffset, Length::from_value(0), Length::from_value(0) };
			break;
	}

	const auto offsetRadius = radius * cos(asin(mOffset/radius));

	const auto segmentCount = mSegments.size();

	const auto segmentAngle = tau/segmentCount;
	double nextAngle = segmentAngle;

	vec<Length, 3> previousPos = { 0, 0, -offsetRadius };

	const auto thickness = GetThickness();

	for (size_t i = 0; i < segmentCount; ++i)
	{
		vec<Length, 3> nextPos;

		switch (mPlane)
		{
			case AxisPlane::XZ:
				nextPos = { -sin(nextAngle) * offsetRadius, Length::from_value(0), -cos(nextAngle) * offsetRadius };
				break;
			case AxisPlane::YZ:
				nextPos = { Length::from_value(0), sin(nextAngle) * offsetRadius, -cos(nextAngle) * offsetRadius };
				break;
		}

		const vec<Length, 3> midPos = (previousPos + nextPos) / 2;
		const auto displacement = nextPos - previousPos;
		const auto len = mag(displacement);
		mSegments[i]->SetSize(len, thickness, thickness);
		mSegments[i]->SetPose(midPos + offset, GetQuatTowards(displacement));

		previousPos = nextPos;
		nextAngle += segmentAngle;
	}
}
