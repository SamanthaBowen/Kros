#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_TreeNodeImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_TreeNodeImpl_hpp

#include <OgreSceneManager.h>

#include "Kros/XrUi/Scenes/Nodes/TreeNode.hpp"

#include "NodeImpl.hpp"

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	class TreeNodeImpl :
		public OgreClassic::NodeImpl
	{
		public:
			TreeNodeImpl(OgreClassicRenderer* renderer, TreeNode* treeNode);
		private:
			TreeNode* mTreeNode;

			virtual void GenerateOgre() override final;
	};
}

#endif
