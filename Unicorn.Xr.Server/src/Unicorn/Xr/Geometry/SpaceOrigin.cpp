#include "SpaceOrigin.hpp"

using namespace std;
using namespace Unicorn::Xr::Geometry;

void SpaceOrigin::SetCurrentSpace(Space currentSpace)
{
	const auto oldSpace = exchange(mCurrentSpace, move(currentSpace));

	mCurrentSpaceOriginsChangedConnection =
		mCurrentSpace.mOrigin->mOriginsChanged.connect([this]() { mOriginsChanged(); });
	mOriginsChanged();

	mCurrentSpaceChanged(oldSpace, mCurrentSpace);
}
