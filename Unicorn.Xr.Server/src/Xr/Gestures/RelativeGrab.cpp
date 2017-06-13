#include "RelativeGrab.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;

RelativeGrab::RelativeGrab(const shared_ptr<Grab> &absolute, const shared_ptr<Entity> &origin) :
	mAbsolute(absolute),
	mOrigin(origin),
	mPoseOriginal(mAbsolute->GetPose().RelativeTo(mOrigin->GetWorldPose()))
{
	for (shared_ptr<Entity> entity = mOrigin; entity != nullptr; entity = entity->GetParent())
	{
		mOriginPoseChangedConnections.push_back
		(
			entity->AddPoseChangedHandler([this] (auto &&o, auto &&n){ mUpdated(); })
		);
	}
}

shared_ptr<Entity> RelativeGrab::GetTarget() const
{
	return mAbsolute->GetTarget();
}

Pose RelativeGrab::GetPose() const
{
	return mAbsolute->GetPose().RelativeTo(mOrigin->GetWorldPose());
}

Pose RelativeGrab::GetOriginalPose() const
{
	return mPoseOriginal;
}
