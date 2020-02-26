#include "Orbit.hpp"

#include <Unicorn/Utils/Math/Constants.hpp>

#include "OrbitHandle.hpp"
#include "OrbitTrack.hpp"

using namespace std;
using namespace boost::units;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Sdk::Simulator::Mockups::Orbiting;

namespace
{
	template <typename E>
	E *AnchorEntity(unique_ptr<E> entity, const unique_ptr<SpatialAnchor> &anchor)
	{
		E *entityPtr = entity.get();

		anchor->SetInnerEntity(move(entity));
		return entityPtr;
	}
}

Orbit::Orbit(Space worldSpace, Space viewerSpace, Length radius) :
	mHandleAnchor(AddChildUnowned(make_unique<SpatialAnchor>(GetSpace(), worldSpace))),
	mHandle(AnchorEntity(make_unique<OrbitHandle>(this, radius, quantity<si::plane_angle>::from_value(tau/16), 2), mHandleAnchor)),
	mTrackWorldXzAnchor(AddChildUnowned(make_unique<SpatialAnchor>(GetSpace(), worldSpace))),
	mTrackWorldXz(AnchorEntity(make_unique<OrbitTrack>(AxisPlane::XZ, radius, 8), mTrackWorldXzAnchor)),
	mTrackWorldYzAnchor(AddChildUnowned(make_unique<SpatialAnchor>(GetSpace(), worldSpace))),
	mTrackWorldYz(AnchorEntity(make_unique<OrbitTrack>(AxisPlane::YZ, radius, 8), mTrackWorldYzAnchor)),
	mTrackViewerXzAnchor(AddChildUnowned(make_unique<SpatialAnchor>(GetSpace(), viewerSpace))),
	mTrackViewerXz(AnchorEntity(make_unique<OrbitTrack>(AxisPlane::XZ, radius, 8), mTrackViewerXzAnchor)),
	mTrackViewerYzAnchor(AddChildUnowned(make_unique<SpatialAnchor>(GetSpace(), viewerSpace))),
	mTrackViewerYz(AnchorEntity(make_unique<OrbitTrack>(AxisPlane::YZ, radius, 8), mTrackViewerYzAnchor))
{
	mHandle->SetPose(Length::from_value(0), Length::from_value(0), -radius);
}

Orbit::~Orbit()
{
}

void Orbit::SetRadius(Length radius)
{
	mHandle->SetRadius(radius);
	mTrackWorldXz->SetRadius(radius);
	mTrackWorldYz->SetRadius(radius);
	mTrackViewerXz->SetRadius(radius);
	mTrackViewerYz->SetRadius(radius);
}
