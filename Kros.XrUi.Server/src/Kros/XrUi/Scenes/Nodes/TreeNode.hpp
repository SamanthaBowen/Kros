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
