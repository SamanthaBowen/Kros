#include "RelativeTouch.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Gestures::detail;

RelativeTouch::RelativeTouch(shared_ptr<Touch> absolute, Space base) :
	mAbsolute(move(absolute)),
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

	mAbsoluteSphereChangedConnection =
		mAbsolute->mSphereChanged.connect
		(
			[this](const auto &, const auto &)
			{
				Update();
			}
		);

	mCurrentSphere = mAbsolute->GetSphereRelativeTo(mBase);
}

optional<Sphere> RelativeTouch::GetSphere() const
{
	return mCurrentSphere;
}

void RelativeTouch::Update()
{
	const auto oldSphere = exchange(mCurrentSphere, mAbsolute->GetSphereRelativeTo(mBase));

	mSphereChanged(oldSphere, mCurrentSphere);
}
