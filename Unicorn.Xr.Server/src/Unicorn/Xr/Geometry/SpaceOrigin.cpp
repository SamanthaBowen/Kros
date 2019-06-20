#include "SpaceOrigin.hpp"

using namespace std;
using namespace std::chrono;
using namespace Unicorn::Xr::Geometry;

SpaceOrigin::SpaceOrigin() :
	mOrigin(nullptr),
	mLastRelationReport(SpaceRelationReport(steady_clock::now(), SpaceRelation::GetNoRelation()))
{
}

/*
void SpaceOrigin::SetCurrentSpace(Space currentSpace)
{
	const auto oldSpace = exchange(mCurrentSpace, move(currentSpace));

	if (mCurrentSpace.mOrigin)
	{
		mCurrentSpaceOriginsChangedConnection =
			mCurrentSpace.mOrigin->mOriginsChanged.connect([this]() { mOriginsChanged(); });
	}
	else
		mCurrentSpaceOriginsChangedConnection.disconnect();

	mOriginsChanged();

	mCurrentSpaceChanged(oldSpace, mCurrentSpace);
}
*/

void SpaceOrigin::Update(Space origin, SpaceRelationReport relationReport)
{
	// TODO:
	throw logic_error("Not yet implemented.");
}
