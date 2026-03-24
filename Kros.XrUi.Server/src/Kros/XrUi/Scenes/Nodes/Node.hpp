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

#ifndef Kros_XrUi_Scenes_Nodes_Node_hpp
#define Kros_XrUi_Scenes_Nodes_Node_hpp

#include <memory>
#include <Kros/Utils/Geometry/Pose.hpp>

namespace Kros::XrUi::Scenes
{
	class Renderer;
	class TreeNode;

	class NodeImpl
	{
		public:
			virtual ~NodeImpl() = default;

			virtual void HandleParentChanged(TreeNode* parent) = 0;
			virtual void HandlePoseChanged(Utils::Geometry::Pose pose) = 0;
			virtual void HandleIsVisibleChanged(bool isVisible) = 0;
	};

	class Node
	{
		friend Renderer;
		friend TreeNode;

		public:
			virtual ~Node() = default;

			Utils::Geometry::Pose GetPose() const;
			void SetPose(Utils::Geometry::Pose pose);

			bool GetIsVisible() const;
			void SetIsVisible(bool isVisible);
		private:
			std::unique_ptr<NodeImpl> mImpl;
			Utils::Geometry::Pose mPose;
			bool mIsVisible;

			Node(std::unique_ptr<NodeImpl> impl);
	};
}

#endif
