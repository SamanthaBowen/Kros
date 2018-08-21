#define BOOST_BIND_NO_PLACEHOLDERS

#include "TrackedEntityMeasurer.hpp"

using namespace std;
using namespace std::placeholders;

using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geolocation;

TrackedEntityMeasurer::TrackedEntityMeasurer(const shared_ptr<Measurer> &originMeasurer, const shared_ptr<Entity> &trackedEntity) :
	RelativeMeasurer(originMeasurer),
	mTrackedEntity(trackedEntity)
{
	trackedEntity->AddPoseChangedHandler
	(
		bind(&TrackedEntityMeasurer::HandleTrackedEntityPoseChanged, this, _2)
	);

	HandleTrackedEntityPoseChanged(trackedEntity->GetPose());
}

void TrackedEntityMeasurer::HandleTrackedEntityPoseChanged(const Pose &newPose)
{
	SetRelativePose(newPose);
}
