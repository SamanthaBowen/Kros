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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "Joint.hpp"

using namespace std;
using namespace std::placeholders;
using namespace boost::qvm;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Variables;

using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;

Joint::Joint() :
	mBone(nullptr),
	mAutoBendVariable(make_shared<StorageVariable<quat<double>>>()),
	mBendVariable(make_shared<WrapperVariable<const quat<double>>>(mAutoBendVariable))
{
}

shared_ptr<Variable<const quat<double>>> Joint::GetBendVariable() const
{
	return mBendVariable;
}

void Joint::SetBendInnerVariable(shared_ptr<Variable<const quat<double>>> bendVariable)
{
	mBendVariable->SetInnerVariable(move(bendVariable));
}

void Joint::SetBone(Bone *bone)
{
	mBone = bone;

	mBoneSpaceRelationChangedConnection =
		mBone->GetMidpointSpace().AddRelationChangedHandler
		(
			GetSpace(), bind(&Joint::HandleBoneSpaceRelationChanged, this, _1, _2)
		);
}

void Joint::HandleBoneSpaceRelationChanged(const SpaceRelation &oldRelation, const SpaceRelation &newRelation)
{
	if (const auto newOrientation = newRelation.Orientation)
		mAutoBendVariable->SetValue(*newOrientation);
	else
		mAutoBendVariable->SetValue(identity_quat<double>());
}
