#define BOOST_BIND_NO_PLACEHOLDERS

#include "SpaceRelation.hpp"

using namespace std;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Geometry::detail;

SpaceRelation::SpaceRelation(Space subject, Space base) :
	mSubject(subject),
	mBase(base),
	mCurrentRelation(subject.RelativeTo(base)),
	mSubjectOriginsChangedConnection
	(
		mSubject.mOrigin->mOriginsChanged.connect(bind(&SpaceRelation::UpdateRelation, this))
	),
	mBaseOriginsChangedConnection
	(
		mBase.mOrigin->mOriginsChanged.connect(bind(&SpaceRelation::UpdateRelation, this))
	)
{
}

void SpaceRelation::UpdateRelation()
{
	const auto oldRelation = exchange(mCurrentRelation, mSubject.RelativeTo(mBase));

	mRelationChanged(oldRelation, mCurrentRelation);
}
