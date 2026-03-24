/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "RelativeGrab.hpp"

#include "Grab.hpp"

using namespace std;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;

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
