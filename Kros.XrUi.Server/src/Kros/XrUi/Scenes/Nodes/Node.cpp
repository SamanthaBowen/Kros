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

#include "Node.hpp"

using namespace std;
using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi::Scenes;

Node::Node(unique_ptr<NodeImpl> impl) :
	mImpl(move(impl)),
	mIsVisible(true)
{
}

Pose Node::GetPose() const
{
	return mPose;
}

void Node::SetPose(Pose pose)
{
	mPose = pose;

	if (mImpl)
		mImpl->HandlePoseChanged(pose);
}

bool Node::GetIsVisible() const
{
	return mIsVisible;
}

void Node::SetIsVisible(bool isVisible)
{
	if (mIsVisible != isVisible)
	{
		mIsVisible = isVisible;

		if (mImpl)
			mImpl->HandleIsVisibleChanged(mIsVisible);
	}
}
