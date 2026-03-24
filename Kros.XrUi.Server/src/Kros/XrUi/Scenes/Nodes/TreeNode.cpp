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
