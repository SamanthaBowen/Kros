#include "TreeNode.hpp"

#include "Kros/XrUi/Scenes/Renderers/Renderer.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes;

TreeNode::TreeNode() :
	Node(Renderer::GetInstance()->MakeTreeNodeImpl(this))
{
}

void TreeNode::AddChild(Node* child)
{
	for (auto iter = mChildren.begin(); iter != mChildren.end(); ++iter)
	{
		if (*iter == child)
			return;
	}

	mChildren.push_back(child);

	if (child->mImpl)
		child->mImpl->HandleParentChanged(this);
}

bool TreeNode::RemoveChild(Node* child)
{
	bool foundChild = false;

	for (auto iter = mChildren.begin(); iter != mChildren.end(); ++iter)
	{
		if (*iter == child)
		{
			mChildren.erase(iter);
			foundChild = true;
			break;
		}
	}

	if (foundChild and child->mImpl)
		child->mImpl->HandleParentChanged(nullptr);

	return foundChild;
}
