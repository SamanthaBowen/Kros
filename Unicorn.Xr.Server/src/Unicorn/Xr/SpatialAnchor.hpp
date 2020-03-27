#ifndef Unicorn_Xr_SpatialAnchor_hpp
#define Unicorn_Xr_SpatialAnchor_hpp

#include <boost/signals2/connection.hpp>

#include "Entity.hpp"
#include "Geometry/Space.hpp"

namespace Unicorn::Xr
{
	class SpatialAnchor :
		public Entity
	{
		public:
			SpatialAnchor(Geometry::Space position, Geometry::Space pitch, Geometry::Space yaw, Geometry::Space roll);
			SpatialAnchor(Geometry::Space position, Geometry::Space orientation);

			virtual ~SpatialAnchor() = default;

			void SetPositionSpace(Geometry::Space positionSpace);
			void SetOrientationSpace(Geometry::Space orientationSpace);
			void SetInnerEntity(Entity *innerEntity);
			void SetInnerEntity(std::unique_ptr<Entity> innerEntity);
		private:
			Entity *mInnerEntity;

			Geometry::Space mPositionAnchor;
			Geometry::Space mPitchAnchor;
			Geometry::Space mYawAnchor;
			Geometry::Space mRollAnchor;

			Geometry::Space mParentSpace;

			boost::signals2::scoped_connection mPositionAnchorRelationChanged;
			boost::signals2::scoped_connection mPitchAnchorRelationChanged;
			boost::signals2::scoped_connection mYawAnchorRelationChanged;
			boost::signals2::scoped_connection mRollAnchorRelationChanged;

			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;

			void UpdateAnchoring();
			void UpdatePose();
	};
}

#endif
