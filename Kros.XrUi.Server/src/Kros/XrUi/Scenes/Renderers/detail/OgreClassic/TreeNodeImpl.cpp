#include "TreeNodeImpl.hpp"

using namespace std;
using namespace Kros::XrUi::Scenes::detail;

OgreClassic::TreeNodeImpl::TreeNodeImpl(OgreClassicRenderer* renderer, TreeNode* treeNode) :
	NodeImpl(renderer),
	mTreeNode(treeNode)
{
}

void OgreClassic::TreeNodeImpl::GenerateOgre()
{
}
