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

#ifndef Kros_Sdk_Simulator_Mockups_Orbiting_OrbitMount_hpp
#define Kros_Sdk_Simulator_Mockups_Orbiting_OrbitMount_hpp

#include <vector>

#include <Kros/XrUi/MovableEntity.hpp>

namespace Kros::Sdk::Simulator::Mockups::Orbiting
{
	class Orbit;
	class OrbitHandle;

	//! \brief Place within the Orbit to mount an Entity.
	class OrbitMount :
		public XrUi::MovableEntity
	{
		friend Orbit;
		friend OrbitHandle;

		public:
			OrbitMount(OrbitHandle *handle, boost::qvm::vec<XrUi::Geometry::Length, 2> offset);
			virtual ~OrbitMount();

			void SetInnerEntity(Entity *innerEntity);
			void SetInnerEntity(std::shared_ptr<Entity> innerEntity);
			void SetInnerEntity(std::unique_ptr<Entity> innerEntity);
		private:
			OrbitHandle *mHandle;
			boost::qvm::vec<XrUi::Geometry::Length, 2> mOffset;
			boost::signals2::scoped_connection mHandlePoseInParentChangedConnection;

			Entity *mInner;

			virtual void HandleParentChanged(XrUi::Entity *oldParent, XrUi::Entity *newParent) override final;
			void UpdatePose();
	};

	inline void OrbitMount::SetInnerEntity(std::shared_ptr<Entity> innerEntity)
	{
		SetInnerEntity(innerEntity.get());

		if (innerEntity)
			AddChild(std::move(innerEntity));
	}

	inline void OrbitMount::SetInnerEntity(std::unique_ptr<Entity> innerEntity)
	{
		SetInnerEntity(innerEntity.get());

		if (innerEntity)
			AddChild(std::move(innerEntity));
	}
}

#endif
