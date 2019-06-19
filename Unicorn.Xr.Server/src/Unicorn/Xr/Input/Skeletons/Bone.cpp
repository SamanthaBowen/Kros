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

Bone::Bone(Site *site0) :
	mSite0(site0),
	mSite1(nullptr),
	mAutoMidpointSpaceOrigin(make_shared<SpaceOrigin>()),
	mMidpointSpaceOrigin(make_shared<SpaceOrigin>()),
	mAutoLengthState(make_shared<StorageState<Length>>()),
	mLengthState(mAutoLengthState)
{
	mMidpointSpaceOrigin->SetCurrentSpace(mAutoMidpointSpaceOrigin->GetPermanentSpace());
}

Site *Bone::GetTailSite()
{
	// TODO: Rename mSite1 to mTailSite.
	return mSite1;
}

Space Bone::GetMidpointSpace() const
{
	return mMidpointSpaceOrigin->GetPermanentSpace();
}

void Bone::SetMidpointCurrentSpace(Space midpointCurrentSpace)
{
	mMidpointSpaceOrigin->SetCurrentSpace(midpointCurrentSpace);
}

shared_ptr<State<const Length>> Bone::GetLengthState() const
{
	return mLengthState;
}

void Bone::SetLengthState(shared_ptr<State<const Length>> lengthState)
{
	mLengthState = lengthState;
}

void Bone::SetSite0(Site *site0)
{
	mSite0 = site0;
}

void Bone::SetSite1(Site *site1)
{
	mSite1 = site1;
	ConnectBranch(site1);

	mSite0->GetSpace().AddRelationChangedHandler
	(
		mSite1->GetSpace(),
		bind(&Bone::UpdateAutoStates, this)
	);

	UpdateAutoStates();
}

void Bone::ConnectBranch(Site *branch)
{
	if (!mSite0)
		throw invalid_argument("Bone needs a first site in order to connect branches.");

	branch->SetCurrentSpace(mSite0->GetSpace());
}

void Bone::UpdateAutoStates()
{
	const auto site0Space = mSite0->GetSpace();
	const auto site1Relation = mSite1->GetSpace().RelativeTo(site0Space);

	if (const auto site1Position = site1Relation.Position)
	{
		auto midpointRelation = site1Relation;
		midpointRelation.Position = *site1Position/2;

		mAutoMidpointSpaceOrigin->SetCurrentSpace(site0Space.OffsetBy(midpointRelation));
		mAutoLengthState->SetValue(mag(*site1Position));
	}
	else
		mAutoMidpointSpaceOrigin->SetCurrentSpace(site0Space.OffsetBy(SpaceRelation::GetNoRelation()));
}
