#include "Skeleton.hpp"

#include "Unicorn/Xr/Handedness.hpp"
#include "Unicorn/Xr/Input/SourceState.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"

using namespace std;
using namespace Unicorn::Aux::Input;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Sources;

/*
shared_ptr<State<const Space>> Skeleton::CreateState(const shared_ptr<SpaceOrigin> &spaceOrigin)
{
	// TODO: class CurrentSpaceState
	return
		make_shared<SourceState<const Space>>
		(
			make_shared<PropertySource<Space>>
			(
				[spaceOrigin]() { return spaceOrigin->GetCurrentSpace(); },
				nullptr,
				[spaceOrigin](auto &&handler) { return spaceOrigin->AddCurrentSpaceChangedHandler(handler); }
			)
		);
}
*/

void Skeleton::ConnectChain(Site& node0)
{
}

void Skeleton::ConnectChain(Joint& node0, Bone& node1)
{
	node0.SetBone(&node1);
	node1.SetSite0(&node0);
}

void Skeleton::ConnectChain(Bone& node0, Joint& node1)
{
	node0.SetSite1(&node1);
}

void Skeleton::ConnectChain(Bone& node0, EndSite& node1)
{
	node0.SetSite1(&node1);
}

void Skeleton::ConnectTree(Bone& root, Site& branch)
{
	root.ConnectBranch(&branch);
}

Skeleton::Skeleton() :
	mOrigin(make_shared<SpaceOrigin>()),
	LeftArm(Handedness::LeftHanded),
	RightArm(Handedness::RightHanded)
{
	LeftArm.Shoulder.SetCurrentSpace(mOrigin->GetPermanentSpace());
	RightArm.Shoulder.SetCurrentSpace(mOrigin->GetPermanentSpace());
}

Space Skeleton::GetSpace() const
{
	return mOrigin->GetPermanentSpace();
}

void Skeleton::SetCurrentSpace(Space currentSpace)
{
	mOrigin->SetCurrentSpace(currentSpace);
}
