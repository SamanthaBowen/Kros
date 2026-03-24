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

#ifndef Kros_XrUi_MovableEntity_hpp
#define Kros_XrUi_MovableEntity_hpp

#include "Entity.hpp"

namespace Kros::XrUi
{
	//! \brief Base class of non-Widget entities that can be moved around by the programmer.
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
