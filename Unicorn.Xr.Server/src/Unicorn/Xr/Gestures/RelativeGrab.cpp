#include "RelativeGrab.hpp"

#include "Grab.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

RelativeGrab::RelativeGrab(const shared_ptr<Grab> &absolute, Space base) :
	mAbsolute(absolute),
	mBase(move(base))
{
	mSpaceRelationChangedConnection =
		base.AddRelationChangedHandler
		(
			mAbsolute->mSpace,
			[this](const auto &oldRelation, const auto &newRelation)
			{
				Update();
			}
		);

	mAbsoluteInfoChangedConnection =
		mAbsolute->mInfoChanged.connect
		(
			[this](auto &&o, auto &&n)
			{
				Update();
			}
		);

	mCurrentInfo = mAbsolute->GetInfoRelativeTo(mBase);
}

Entity *RelativeGrab::GetTarget() const
{
	return mAbsolute->GetTarget();
}

optional<Pose> RelativeGrab::GetPose() const
{
	if (mCurrentInfo)
		return mCurrentInfo->GetPose();
	else
		return nullopt;
}

shared_ptr<Grab> RelativeGrab::GetAbsolute() const
{
	return mAbsolute;
}

void RelativeGrab::Update()
{
	const auto oldInfo = exchange(mCurrentInfo, mAbsolute->GetInfoRelativeTo(mBase));

	mInfoChanged(oldInfo, mCurrentInfo);
}
