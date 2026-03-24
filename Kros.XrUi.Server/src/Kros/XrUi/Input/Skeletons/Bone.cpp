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

#include "Bone.hpp"

#include "Skeleton.hpp"

using namespace std;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Variables;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;

Bone::Bone() :
	Bone(nullptr)
{
}

Bone::Bone(Site *head) :
	mHead(head),
	mTail(nullptr),
	mAutoMidpointSpaceOrigin(make_shared<SpaceOrigin>()),
	mMidpointSpaceOrigin(make_shared<SpaceOrigin>()),
	mAutoLengthVariable(make_shared<StorageVariable<Length>>()),
	mLengthVariable(make_shared<WrapperVariable<const Length>>(mAutoLengthVariable))
{
	mMidpointSpaceOrigin->Update(mAutoMidpointSpaceOrigin, SpaceRelation::GetIdentity());
}

Site *Bone::GetTail()
{
	return mTail;
}

Space Bone::GetMidpointSpace() const
{
	return mMidpointSpaceOrigin;
}

shared_ptr<SpaceOrigin> Bone::GetMidpointSpaceOrigin()
{
	return mMidpointSpaceOrigin;
}

shared_ptr<Variable<const Length>> Bone::GetLengthVariable() const
{
	return mLengthVariable;
}

void Bone::SetLengthInnerVariable(shared_ptr<Variable<const Length>> lengthVariable)
{
	mLengthVariable->SetInnerVariable(move(lengthVariable));
}

void Bone::SetHead(Site *head)
{
	mHead = head;
}

void Bone::SetTail(Site *tail)
{
	mTail = tail;
	ConnectBranch(tail);

	mTail->GetSpace().AddRelationChangedHandler
	(
		mHead->GetSpace(),
		bind(&Bone::UpdateAutoVariables, this)
	);

	UpdateAutoVariables();
}

void Bone::ConnectBranch(Site *branch)
{
	if (!mHead)
		throw invalid_argument("Bone needs a head site in order to connect branches.");

	branch->GetSpaceOrigin()->Update(mHead->GetSpace(), SpaceRelation::GetIdentity());
}

void Bone::UpdateAutoVariables()
{
	const auto headSpace = mHead->GetSpace();
	const auto tailPose = mTail->GetSpace().RelativeTo(headSpace).GetPose();

	if (tailPose)
	{
		auto midpointPose = *tailPose;
		midpointPose.Position = tailPose->Position/2;

		// TODO: Head should rotate too.
		mAutoMidpointSpaceOrigin->Update(headSpace, SpaceRelation::GetStaticRelation(midpointPose));
		mAutoLengthVariable->SetValue(mag(tailPose->Position));
	}
	else
		mAutoMidpointSpaceOrigin->Update(headSpace, SpaceRelation::GetNoRelation());
}
