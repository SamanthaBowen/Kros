#define BOOST_BIND_NO_PLACEHOLDERS

#include "SpaceRelationVariable.hpp"

using namespace std;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Geometry::detail;

SpaceRelationVariable::SpaceRelationVariable(Space subject, Space base) :
	mSubject(subject),
	mBase(base),
	mCurrentRelation(subject.RelativeTo(base))
{
	UpdateOriginsChangedConnections();
}

void SpaceRelationVariable::UpdateOriginsChangedConnections()
{
	// TODO: Make this more efficient.
	// TODO: Casual multithreading will break this very badly.

	mSubjectOriginsChangedConnections.clear();
	mBaseOriginsChangedConnections.clear();

	const auto commonOrigin = SpaceOrigin::GetCommonOrigin(mSubject.mOrigin, mBase.mOrigin);

	for (auto itr = mSubject.mOrigin; itr != commonOrigin; itr = itr->mOrigin)
	{
		mSubjectOriginsChangedConnections.push_back
		(
			itr->mChanged.connect
			(
				[this](bool originChanged)
				{
					if (originChanged)
						UpdateOriginsChangedConnections();

					UpdateRelation();
				}
			)
		);
	}

	for (auto itr = mBase.mOrigin; itr != commonOrigin; itr = itr->mOrigin)
	{
		mBaseOriginsChangedConnections.push_back
		(
			itr->mChanged.connect
			(
				[this](bool originChanged)
				{
					if (originChanged)
						UpdateOriginsChangedConnections();

					UpdateRelation();
				}
			)
		);
	}
}

void SpaceRelationVariable::UpdateRelation()
{
	const auto oldRelation = exchange(mCurrentRelation, mSubject.RelativeTo(mBase));

	mRelationChanged(oldRelation, mCurrentRelation);
}
