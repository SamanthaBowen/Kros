#include "RelativePush.hpp"

#include "Push.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

RelativePush::RelativePush(const shared_ptr<Push> &absolute, Space base) :
	mAbsolute(absolute),
	mBase(base)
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

optional<Box> RelativePush::GetBox() const
{
	if (mCurrentInfo)
		return mCurrentInfo->GetBox();
	else
		return nullopt;
}

optional<vec<double, 3>> RelativePush::GetDirection() const
{
	if (mCurrentInfo)
		return mCurrentInfo->GetDirection();
	else
		return nullopt;
}

shared_ptr<Push> RelativePush::GetAbsolute() const
{
	return mAbsolute;
}

void RelativePush::Update()
{
	const auto oldInfo = exchange(mCurrentInfo, mAbsolute->GetInfoRelativeTo(mBase));

	mInfoChanged(oldInfo, mCurrentInfo);
}
