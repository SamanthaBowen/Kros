#ifndef Unicorn_Xr_Root_hpp
#define Unicorn_Xr_Root_hpp

#include "Entity.hpp"
#include "detail/Theme.hpp"
#include "Geometry/SpaceOrigin.hpp"

namespace Ogre
{
	class SceneNode;
}

namespace Unicorn::Xr
{
	/*!
		\brief A root Entity of which all entities are children of.
	*/
	class Root :
		public Entity
	{
		public:
			Root();

			// Let child system be public for Root.
			using Entity::GetChildren;
			using Entity::AddChild;
			using Entity::AddChildUnowned;
			using Entity::RemoveChild;
			using Entity::AddChildAddedHandler;
			using Entity::RemoveChildAddedHandler;
			using Entity::AddChildRemovedHandler;
			using Entity::RemoveChildRemovedHandler;

			using Entity::InjectGesture;

			const detail::Theme &GetTheme() const;
		private:
			std::shared_ptr<Geometry::SpaceOrigin> mOrigin;
			detail::Theme mTheme;

			using Entity::SetParent;
	};
}

#endif
