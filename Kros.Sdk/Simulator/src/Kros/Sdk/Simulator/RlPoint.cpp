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

#include "RlPoint.hpp"

using namespace std;
using namespace Kros::XrUi::Geometry;
using namespace Kros::Sdk::Simulator;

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
