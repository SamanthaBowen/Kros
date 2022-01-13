#ifndef Kros_XrUi_Scenes_Renderers_detail_OgreClassic_SceneImpl_hpp
#define Kros_XrUi_Scenes_Renderers_detail_OgreClassic_SceneImpl_hpp

#include <OgreSceneManager.h>

#include "Kros/XrUi/Scenes/Nodes/TreeNode.hpp"

#include "NodeImpl.hpp"

namespace Kros::XrUi::Scenes
{
	class Scene;
}

namespace Kros::XrUi::Scenes::detail::OgreClassic
{
	class SceneImpl :
		public OgreClassic::NodeImpl
	{
		public:
			SceneImpl(OgreClassicRenderer* renderer, Scene* scene);
		private:
			Scene* mScene;
			std::unique_ptr<Ogre::SceneManager> mSceneManager;

			virtual void GenerateOgre() override final;
	};
}

#endif
