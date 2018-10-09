#include "RelativeGrab.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;

RelativeGrab::RelativeGrab(const shared_ptr<Grab> &absolute, Entity *origin) :
	mAbsolute(absolute),
	mOrigin(origin->shared_from_this()),
	mPoseOriginal(mAbsolute->GetPose().RelativeTo(mOrigin->GetAbsolutePose()))
{
	mAbsolutePoseChangedConnection =
		mAbsolute->AddPoseChangedHandler
		(
			[this](auto &&o, auto &&n)
			{
				const Pose &originAbsPose = mOrigin->GetAbsolutePose();

				mUpdated();
				mPoseChanged(o.RelativeTo(originAbsPose), n.RelativeTo(originAbsPose));
			}
		);

	mOriginAbsolutePoseChangedConnection =
	(
		mOrigin->AddAbsolutePoseChangedHandler
		(
			[this](auto &&oldOrigin, auto &&newOrigin)
			{
				const Pose &abs = mAbsolute->GetPose();

				mUpdated();
				mPoseChanged(abs.RelativeTo(oldOrigin), abs.RelativeTo(newOrigin));
			}
		)
	);
}

shared_ptr<Entity> RelativeGrab::GetTarget() const
{
	return mAbsolute->GetTarget();
}

Pose RelativeGrab::GetPose() const
{
	return mAbsolute->GetPose().RelativeTo(mOrigin->GetAbsolutePose());
}

Pose RelativeGrab::GetOriginalPose() const
{
	return mPoseOriginal;
}

shared_ptr<Grab> RelativeGrab::GetAbsolute() const
{
	return mAbsolute;
}
