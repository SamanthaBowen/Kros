#ifndef Unicorn_Xr_Root_hpp
#define Unicorn_Xr_Root_hpp

#include <OgreSceneNode.h>
#include "Entity.hpp"

namespace Unicorn
{
namespace Xr
{
	class Root :
		public Entity
	{
		// TODO: Throw exception on SetParent.

		public:
			Root(Ogre::SceneNode *sceneNode);
		protected:
			virtual void UpdateSceneNode() override;
	};
}
}

#endif
