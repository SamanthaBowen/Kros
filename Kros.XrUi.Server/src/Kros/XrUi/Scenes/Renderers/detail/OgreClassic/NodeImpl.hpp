#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_NodeImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_NodeImpl_hpp

#include <OgreSceneManager.h>

#include "Kros/XrUi/Scenes/Nodes/Node.hpp"

namespace Kros::XrUi::Scenes
{
	class OgreClassicRenderer;
}

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	class NodeImpl :
		public Scenes::NodeImpl
	{
		public:
			NodeImpl(OgreClassicRenderer* renderer);

			virtual void HandleParentChanged(TreeNode* parent) override final;
			virtual void HandlePoseChanged(Utils::Geometry::Pose pose) override final;
			virtual void HandleIsVisibleChanged(bool isVisible) override final;
		protected:
			Ogre::SceneNode* mSceneNode;
		private:
			OgreClassicRenderer *const mRenderer;

			bool mIsVisibleSpecified;
			bool mIsVisibleEffective;

			void UpdateEffectiveVisibility(bool parentIsVisibleEffective);
			virtual void GenerateOgre() = 0;
	};
}

#endif
