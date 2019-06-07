#include "SpaceOrigin.hpp"

using namespace std;
using namespace Unicorn::Xr::Geometry;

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
