#ifndef Unicorn_Sdk_Simulator_Mockups_Orbiting_OrbitMount_hpp
#define Unicorn_Sdk_Simulator_Mockups_Orbiting_OrbitMount_hpp

#include <vector>

#include <Unicorn/Xr/MovableEntity.hpp>

namespace Unicorn::Sdk::Simulator::Mockups::Orbiting
{
	class Orbit;
	class OrbitHandle;

	//! \brief Place within the Orbit to mount an Entity.
	class OrbitMount :
		public Xr::MovableEntity
	{
		friend Orbit;
		friend OrbitHandle;

		public:
			OrbitMount(OrbitHandle *handle, boost::qvm::vec<Xr::Geometry::Length, 2> offset);
			virtual ~OrbitMount();

			void SetInnerEntity(Entity *innerEntity);
			void SetInnerEntity(std::shared_ptr<Entity> innerEntity);
			void SetInnerEntity(std::unique_ptr<Entity> innerEntity);
		private:
			OrbitHandle *mHandle;
			boost::qvm::vec<Xr::Geometry::Length, 2> mOffset;
			boost::signals2::scoped_connection mHandlePoseInParentChangedConnection;

			Entity *mInner;

			virtual void HandleParentChanged(Xr::Entity *oldParent, Xr::Entity *newParent) override final;
			void UpdatePose();
	};

	inline void OrbitMount::SetInnerEntity(Entity *innerEntity)
	{
		if (mInner)
			RemoveChild(mInner);

		if (innerEntity)
			mInner = AddChild(innerEntity);
		else
			mInner = innerEntity;
	}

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
