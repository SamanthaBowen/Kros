#define BOOST_BIND_NO_PLACEHOLDERS

#include "SpaceRelationVariable.hpp"

using namespace std;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Geometry::detail;

SpaceRelationVariable::SpaceRelationVariable(Space subject, Space base) :
	mSubject(subject),
	mBase(base),
	mCurrentRelation(subject.RelativeTo(base)),
	mSubjectOriginsChangedConnection
	(
		mSubject.mOrigin->mOriginsChanged.connect(bind(&SpaceRelationVariable::UpdateRelation, this))
	),
	mBaseOriginsChangedConnection
	(
		mBase.mOrigin->mOriginsChanged.connect(bind(&SpaceRelationVariable::UpdateRelation, this))
	)
{
}

void SpaceRelationVariable::UpdateRelation()
{
	const auto oldRelation = exchange(mCurrentRelation, mSubject.RelativeTo(mBase));

	mRelationChanged(oldRelation, mCurrentRelation);
}
