#include "RlMarker.hpp"

#include <limits>

#include "Unicorn/Xr/Reference/Metric.hpp"
#include "Unicorn/Sdk/Simulator/Reference/Colors.hpp"

#include "Station.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace boost::units;
using namespace Unicorn::Utils::Geometry;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Reference;

RlMarker::RlMarker(Station *station, shared_ptr<const RlPoint> point) :
	MinimalWindow("RL Marker", Black),
	mStation(station),
	mViewer(mStation->GetViewer()),
	mPoint(move(point))
{
	mPointPositioningChangedConnection =
		mPoint->AddPositioningChangedHandler(mStation->GetSpace(), bind(&RlMarker::HandlePointPositioningChanged, this, _1, _2));
}

bool RlMarker::GetPointingTargetableImpl() const
{
	return true;
}

void RlMarker::UpdatePose()
{
	constexpr auto infLength = quantity<si::length>::from_value(numeric_limits<double>::infinity());

	const auto positioning = mPoint->GetPositioning(mStation->GetSpace());

	vec<double, 3> pointDirection;
	quantity<si::length> pointDepth;

	if (get_if<nullopt_t>(&positioning))
	{
		SetSpecifiedIsPresented(false);
	}
	else
	{
		if (const auto ray = get_if<Ray>(&positioning))
		{
			const auto layer = mViewer->GetRlLayer();
			const auto approximateDepth = layer ? layer->GetApproximateDepth() : infLength;

			if (approximateDepth == infLength)
			{
				pointDirection = ray->GetDirection();
				pointDepth = infLength;
			}
			else
			{
				const auto point = ray->GetPointAtLength(approximateDepth);
				pointDepth = mag(point);
				pointDirection = point/pointDepth;
			}
		}
		else if (const auto point = get_if<vec<quantity<si::length>, 3>>(&positioning))
		{
			pointDepth = mag(*point);
			pointDirection = *point/pointDepth;
		}
		else
			throw logic_error("Internal Unicorn Error: Unexpected variant value.");

		const auto stationOrbit = mViewer->GetStationOrbit();
		const auto stationRadius = stationOrbit ? stationOrbit->GetRadius() : 0.5*m;
		const auto maximumDepth = GetIsBeingPointedAt() ? stationRadius : stationRadius + 0.5*m;
		pointDepth = min(pointDepth, maximumDepth);

		const vec<double, 3> crossed = cross(vec<double, 3> { 0, 0, -1 }, pointDirection);
		const auto crossedMag = mag(crossed);
		const quat<double> orientation = rot_quat(crossed/crossedMag, asin(crossedMag));
		SetPose(pointDirection * pointDepth, orientation);

		SetSpecifiedIsPresented(true);
	}
}

void RlMarker::HandlePointPositioningChanged(const RlPositioning &oldPositioning, const RlPositioning &newPositioning)
{
	UpdatePose();
}
