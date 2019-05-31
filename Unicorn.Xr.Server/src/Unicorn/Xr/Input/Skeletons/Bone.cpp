#define BOOST_BIND_NO_PLACEHOLDERS

#include "Bone.hpp"

#include "Skeleton.hpp"

using namespace std;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::Skeletons;

Bone::Bone() :
	mSite0(nullptr),
	mSite1(nullptr),
	mAutoMidpointSpaceOrigin(make_shared<SpaceOrigin>()),
	mMidpointSpaceOrigin(make_shared<SpaceOrigin>()),
	mAutoLengthState(make_shared<StorageState<Length>>()),
	mLengthState(mAutoLengthState)
{
	mMidpointSpaceOrigin->SetCurrentSpace(mAutoMidpointSpaceOrigin->GetPermanentSpace());
}

Space Bone::GetMidpointSpace() const
{
	return mMidpointSpaceOrigin->GetPermanentSpace();
}

shared_ptr<State<const Length>> Bone::GetLengthState() const
{
	return mLengthState;
}

void Bone::SetSite0(Site *site0)
{
	mSite0 = site0;
}

void Bone::SetSite1(Site *site1)
{
	mSite1 = site1;
	ConnectBranch(site1);

	// TODO: AddSpaceChainChangedHandler, Space.AddOriginChangedHandler, or Space.AddRelationChangedHandler(Space base, Handler&&)?
	mSite0->GetCurrentSpaceState()->AddValueChangedHandler(bind(&Bone::UpdateAutoStates, this));

	UpdateAutoStates();
}

void Bone::ConnectBranch(Site *branch)
{
	if (!mSite1)
		throw invalid_argument("Bone needs a first site in order to connect branches.");

	branch->SetCurrentSpace(mSite0->GetPermanentSpace());
}

void Bone::UpdateAutoStates()
{
	const auto site0Space = mSite0->GetPermanentSpace();
	const auto site1Offset = *(mSite1->GetPermanentSpace().RelativeTo(site0Space));

	auto midpointOffset = site1Offset;
	midpointOffset.Position /= 2;

	mAutoMidpointSpaceOrigin->SetCurrentSpace(site0Space.OffsetBy(midpointOffset));
	mAutoLengthState->SetValue(mag(site1Offset.Position));
}
