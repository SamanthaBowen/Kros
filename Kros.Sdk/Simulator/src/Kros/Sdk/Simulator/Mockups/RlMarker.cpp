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

#include "RlMarker.hpp"

#include <limits>

#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include "Station.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace boost::units;
using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::Sdk::Simulator;
using namespace Kros::Sdk::Simulator::Mockups;

RlMarker::RlMarker(Station *station, shared_ptr<const RlPoint> point) :
	MinimalWindow("RL Marker", Black),
	mStation(station),
	mViewer(mStation->GetViewer()),
	mStationOrbit(mViewer->GetStationOrbit()),
	mPoint(move(point))
{
	if (!mStationOrbit)
		throw invalid_argument("Station's Viewer does not have a Station Orbit.");

	mPointPositioningChangedConnection =
		mPoint->AddPositioningChangedHandler(mStation->GetSpace(), bind(&RlMarker::HandlePointPositioningChanged, this, _1, _2));
}

bool RlMarker::GetPointingTargetableImpl() const
{
	return true;
}

namespace
{
	// TODO: Move to Utils::Geometry::look_at_quat

	std::optional<quat<double>> LookAt(vec<double, 3> fwd, vec<double, 3> near_up)
	{
		if (!(mag_sqr(fwd) > 0)) return std::nullopt;
		normalize(fwd);
		auto right = cross(fwd, near_up);
		if (!(mag_sqr(right) > 0))
		{
			right = cross(fwd, vec<double, 3> { 1, 0, 0 });

			if (!(mag_sqr(right) > 0))
				right = cross(fwd, vec<double, 3> { 0, 1, 0 });
		}
		normalize(right);
		const auto up = cross(right, fwd);
		mat<double, 3, 3> m;
		col<0>(m) = right;
		col<1>(m) = up;
		col<2>(m) = -fwd;
		return normalized(convert_to<quat<double>>(m));
	}

	std::optional<quat<double>> LookAt(vec<double, 3> from, vec<double, 3> at, vec<double, 3> near_up)
	{
		return LookAt(at - from, near_up);
	}
}

void RlMarker::UpdatePose()
{
	constexpr auto infLength = quantity<si::length>::from_value(numeric_limits<double>::infinity());

	const auto positioning = mPoint->GetPositioning(mStationOrbit->GetSpace());

	vec<double, 3> pointDirection;
	quantity<si::length> pointDepth;

	if (get_if<nullopt_t>(&positioning))
		SetSpecifiedIsPresented(false);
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
			throw logic_error("Internal Kros Error: Unexpected variant value.");

		const auto stationRadius = mStationOrbit ? mStationOrbit->GetRadius() : 0.5*m;
		//const auto maximumDepth = GetIsBeingPointedAt() ? stationRadius : stationRadius + 0.5*m;
		const auto maximumDepth = stationRadius;
		pointDepth = min(pointDepth, maximumDepth);

		quat<double> orientation = LookAt(pointDirection, vec<double, 3> { 0, 1, 0 }).value_or(identity_quat<double>());
		/*
		const vec<double, 3> crossed = cross(vec<double, 3> { 0, 0, -1 }, pointDirection);
		const auto crossedMag = mag(crossed);
		
		if (crossedMag != 0)
			orientation = rot_quat(crossed/crossedMag, asin(crossedMag));
		else
			orientation = identity_quat<double>();
		*/

		const auto pose = Pose(pointDirection * pointDepth, orientation);

		if (mStationOrbit)
			SetPose(mStationOrbit->GetSpace().OffsetBy(pose).GetRelationPose(mStation->GetSpace()).value());
		else
			SetPose(pose);

		SetSpecifiedIsPresented(true);
	}
}

void RlMarker::HandlePointPositioningChanged(const RlPositioning &oldPositioning, const RlPositioning &newPositioning)
{
	UpdatePose();
}
