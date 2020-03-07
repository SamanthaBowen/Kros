#ifndef Unicorn_Sdk_Simulator_Mockups_Orbiting_OrbitMount_hpp
#define Unicorn_Sdk_Simulator_Mockups_Orbiting_OrbitMount_hpp

#include <vector>

#include <Unicorn/Xr/MovableEntity.hpp>

namespace Unicorn::Sdk::Simulator::Mockups::Orbiting
{
	class Orbit;

	class OrbitMount :
		public Xr::MovableEntity
	{
		friend Orbit;

		public:
			OrbitMount();
			virtual ~OrbitMount();

			void SetInnerEntity(Entity *innerEntity);
			void SetInnerEntity(std::shared_ptr<Entity> innerEntity);
			void SetInnerEntity(std::unique_ptr<Entity> innerEntity);
		private:
			Entity *mInner;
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
