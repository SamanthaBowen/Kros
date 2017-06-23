#ifndef Unicorn_Xr_Root_hpp
#define Unicorn_Xr_Root_hpp

#include <OgreSceneNode.h>

#include "Entity.hpp"
#include "detail/Theme.hpp"

namespace Unicorn
{
namespace Xr
{
	class Root :
		public Entity
	{
		// TODO: Throw exception on SetParent.

		public:
			Root(XrSession *session, Ogre::SceneNode *sceneNode);

			// Let child system be public for Root.
			using Entity::GetChildren;
			using Entity::AddChild;
			using Entity::RemoveChild;
			using Entity::AddChildAddedHandler;
			using Entity::RemoveChildAddedHandler;
			using Entity::AddChildRemovedHandler;
			using Entity::RemoveChildRemovedHandler;

			using Entity::InjectGesture;

			virtual XrSession *GetSession() const override;

			detail::Theme &GetTheme();
		protected:
			virtual void HandleSceneChanged() override;
		private:
			XrSession *mSession;
			detail::Theme mTheme;
	};
}
}

#endif
