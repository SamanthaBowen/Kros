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
