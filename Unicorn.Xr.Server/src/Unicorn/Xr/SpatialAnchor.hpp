#ifndef Unicorn_Xr_SpatialAnchor_hpp
#define Unicorn_Xr_SpatialAnchor_hpp

#include <boost/signals2/connection.hpp>

#include "Entity.hpp"
#include "Geometry/Space.hpp"

namespace Unicorn::Xr
{
	/*!
		\brief Holds an inner entity and moves based on the given Spaces to use as anchors.
	*/
	class SpatialAnchor :
		public Entity
	{
		public:
			/*!
				\brief Construct using a position, pitch, yaw, and roll anchors.

				\param position The Space to share the position with.
				\param pitch The Space to share the pitch with.
				\param yaw The Space to share the yaw with.
				\param roll The Space to share the roll with.
			*/
			SpatialAnchor(Geometry::Space position, Geometry::Space pitch, Geometry::Space yaw, Geometry::Space roll);

			/*!
				\brief Construct using a Position and Orientation anchors.

				\param position The Space to share the position with.
				\param orientation The Space to share the pitch, yaw, and roll with.
			*/
			SpatialAnchor(Geometry::Space position, Geometry::Space orientation);

			virtual ~SpatialAnchor() = default;

			/*!
				\brief Set the Space to share the position with.
			*/
			void SetPositionSpace(Geometry::Space positionSpace);

			/*!
				\brief Set the Space to share the pitch, yaw, and roll with.
			*/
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
