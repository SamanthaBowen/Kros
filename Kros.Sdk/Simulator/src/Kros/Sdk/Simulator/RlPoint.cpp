#include "RlPoint.hpp"

using namespace std;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Sdk::Simulator;

RlPoint::RlPointRelationship::RlPointRelationship(Space base, shared_ptr<const RlPoint> point) :
	mBase(move(base)),
	mPoint(move(point))
{
	mPointSpaceRelationChangedConnection =
		mPoint->mSpace.AddRelationChangedHandler
		(
			mBase,
			[this](const auto &oldRelation, const auto &newRelation)
			{
				mPositioningChanged
				(
					mPoint->mPositioning.Transformed(oldRelation.GetPose()),
					mPoint->mPositioning.Transformed(newRelation.GetPose())
				);
			}
		);

	mPointPositioningChangedConnection =
		mPoint->mPositioningChanged.connect
		(
			[this](const auto &oldPositioning, const auto &newPositioning)
			{
				const auto pose = mPoint->mSpace.GetRelationPose(mBase);

				mPositioningChanged
				(
					oldPositioning.Transformed(pose),
					newPositioning.Transformed(pose)
				);
			}
		);
}

RlPoint::RlPoint(Space space) :
	mSpace(move(space))
{
}

RlPositioning RlPoint::GetPositioning(const Space &base) const
{
	return mPositioning.Transformed(mSpace.RelativeTo(base).GetPose());
}

void RlPoint::SetPositioning(RlPositioning positioning)
{
	const auto oldPositioning = exchange(mPositioning, positioning);

	mPositioningChanged(oldPositioning, mPositioning);
}

shared_ptr<RlPoint::RlPointRelationship> RlPoint::CreateRelationship(Space base) const
{
	return make_shared<RlPointRelationship>(move(base), shared_from_this());
}
