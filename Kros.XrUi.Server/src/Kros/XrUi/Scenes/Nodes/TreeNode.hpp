#ifndef Kros_XrUi_Scenes_Nodes_TreeNode_hpp
#define Kros_XrUi_Scenes_Nodes_TreeNode_hpp

#include <vector>

#include "Node.hpp"

namespace Kros::XrUi::Scenes
{
	class TreeNode :
		public Node
	{
		public:
			TreeNode();

			void AddChild(Node* child);
			bool RemoveChild(Node* child);
		private:
			std::vector<Node*> mChildren;
	};
}

#endif
