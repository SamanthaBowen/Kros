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

#include "Skeleton.hpp"

#include "Kros/XrUi/Handedness.hpp"
#include "Kros/XrUi/Sources/PropertySource.hpp"

using namespace std;
using namespace Kros::Aux::Input;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::XrUi::Sources;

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
