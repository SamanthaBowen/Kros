#ifndef Unicorn_Xr_Root_hpp
#define Unicorn_Xr_Root_hpp

#include "Entity.hpp"
#include "detail/Theme.hpp"

namespace Ogre
{
	class SceneNode;
}

namespace Unicorn
{
namespace Xr
{
	/*!
		\brief A root Entity of which all entities are children of.
	*/
	class Root :
		public Entity
	{
		// TODO: Throw exception on SetParent.

		public:
			/*!
				\brief Construct

				\param session The session.
				\param sceneNode The OGRE scene node to attach to.
			*/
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

			const detail::Theme &GetTheme() const;
		protected:
			virtual void HandleSceneChanged() override;
		private:
			XrSession *mSession;
			detail::Theme mTheme;
	};
}
}

#endif
