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

#include "RelativeTouch.hpp"

using namespace std;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Gestures::detail;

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
