#define BOOST_BIND_NO_PLACEHOLDERS

#include "Bone.hpp"

#include "Skeleton.hpp"

using namespace std;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::Skeletons;

Bone::Bone() :
	Bone(nullptr)
{
}

Bone::Bone(Site *head) :
	mHead(head),
	mTail(nullptr),
	mAutoMidpointSpaceOrigin(make_shared<SpaceOrigin>()),
	mMidpointSpaceOrigin(make_shared<SpaceOrigin>()),
	mAutoLengthState(make_shared<StorageState<Length>>()),
	mLengthState(mAutoLengthState)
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

shared_ptr<State<const Length>> Bone::GetLengthState() const
{
	return mLengthState;
}

void Bone::SetLengthState(shared_ptr<State<const Length>> lengthState)
{
	mLengthState = lengthState;
}

void Bone::SetHead(Site *head)
{
	mHead = head;
}

void Bone::SetTail(Site *tail)
{
	mTail = tail;
	ConnectBranch(tail);

	// TODO: Shouldn't this be Tail relative to Head, not Head releative to Tail?
	mHead->GetSpace().AddRelationChangedHandler
	(
		mTail->GetSpace(),
		bind(&Bone::UpdateAutoStates, this)
	);

	UpdateAutoStates();
}

void Bone::ConnectBranch(Site *branch)
{
	if (!mHead)
		throw invalid_argument("Bone needs a head site in order to connect branches.");

	branch->GetSpaceOrigin()->Update(mHead->GetSpace(), SpaceRelation::GetIdentity());
}

void Bone::UpdateAutoStates()
{
	const auto headSpace = mHead->GetSpace();
	const auto tailPose = mTail->GetSpace().RelativeTo(headSpace).GetPose();

	if (tailPose)
	{
		auto midpointPose = *tailPose;
		midpointPose.Position = tailPose->Position/2;

		// TODO: Head should rotate too.
		mAutoMidpointSpaceOrigin->Update(headSpace, SpaceRelation::GetStaticRelation(midpointPose));
		mAutoLengthState->SetValue(mag(tailPose->Position));
	}
	else
		mAutoMidpointSpaceOrigin->Update(headSpace, SpaceRelation::GetNoRelation());
}
