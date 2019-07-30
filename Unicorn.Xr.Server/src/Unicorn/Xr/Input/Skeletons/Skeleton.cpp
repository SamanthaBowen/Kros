#include "Skeleton.hpp"

#include "Unicorn/Xr/Handedness.hpp"
#include "Unicorn/Xr/Sources/PropertySource.hpp"

using namespace std;
using namespace Unicorn::Aux::Input;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Sources;

void Skeleton::ConnectChain(Site& node0)
{
}

void Skeleton::ConnectChain(Joint& node0, Bone& node1)
{
	node0.SetBone(&node1);
	node1.SetHead(&node0);
}

void Skeleton::ConnectChain(Bone& node0, Joint& node1)
{
	node0.SetTail(&node1);
}

void Skeleton::ConnectChain(Bone& node0, EndSite& node1)
{
	node0.SetTail(&node1);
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
	LeftArm.Shoulder.GetSpaceOrigin()->Update(mOrigin, SpaceRelation::GetIdentity());
	RightArm.Shoulder.GetSpaceOrigin()->Update(mOrigin, SpaceRelation::GetIdentity());
}

Space Skeleton::GetSpace() const
{
	return mOrigin;
}

shared_ptr<SpaceOrigin> Skeleton::GetSpaceOrigin()
{
	return mOrigin;
}
