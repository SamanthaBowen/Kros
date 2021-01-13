#define BOOST_BIND_NO_PLACEHOLDERS

#include "TrackedEntityMeasurer.hpp"

using namespace std;
using namespace std::placeholders;

using namespace Kros::Aux::Geolocation;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geolocation;

TrackedEntityMeasurer::TrackedEntityMeasurer(const shared_ptr<Measurer> &originMeasurer, Entity *trackedEntity) :
	RelativeMeasurer(originMeasurer),
	mTrackedEntity(trackedEntity)
{
	mTrackedDestroyed =
		mTrackedEntity->AddDestroyedHandler
		(
			bind(&TrackedEntityMeasurer::HandleTrackedEntityDestroyed, this)
		);

	mTrackedPosedChanged =
		trackedEntity->AddPoseChangedHandler
		(
			bind(&TrackedEntityMeasurer::HandleTrackedEntityPoseChanged, this, _2)
		);

	HandleTrackedEntityPoseChanged(trackedEntity->GetPose());
}

void TrackedEntityMeasurer::HandleTrackedEntityDestroyed()
{
	mTrackedDestroyed.disconnect();
	mTrackedEntity = nullptr;
}

void TrackedEntityMeasurer::HandleTrackedEntityPoseChanged(const Pose &newPose)
{
	SetRelativePose(newPose);
}
