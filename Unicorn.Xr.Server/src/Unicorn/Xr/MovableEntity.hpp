#ifndef Unicorn_Xr_MovableEntity_hpp
#define Unicorn_Xr_MovableEntity_hpp

#include "Entity.hpp"

namespace Unicorn::Xr
{
	/*!
		\brief Base class of non-Widget entities that can be moved around by the programmer.
	*/
	class MovableEntity :
		public Entity
	{
		public:
			MovableEntity();
			MovableEntity(const Utils::Text::utf8 &name);
			MovableEntity(Utils::Text::utf8 &&name);

			virtual ~MovableEntity() = default;

			using Entity::SetPose;
			using Entity::SetPosition;
			using Entity::SetOrientation;
			using Entity::SetAbsoluteOrientation;
	};
}

#endif
