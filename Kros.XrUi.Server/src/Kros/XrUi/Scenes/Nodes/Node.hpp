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
