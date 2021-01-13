#ifndef Unicorn_Sdk_Simulator_Mockups_Orbiting_Orbit_hpp
#define Unicorn_Sdk_Simulator_Mockups_Orbiting_Orbit_hpp

#include <Unicorn/Xr/Entity.hpp>
#include <Unicorn/Xr/SpatialAnchor.hpp>

namespace Unicorn::Sdk::Simulator::Mockups::Orbiting
{
	class OrbitHandle;
	class OrbitTrack;
	class OrbitMount;

	//! \brief Orbit system intended for mounting a Station in a way that it can orbit around the user.
	class Orbit :
		public Xr::Entity
	{
		friend OrbitHandle;

		public:
			Orbit(Xr::Geometry::Space worldSpace, Xr::Geometry::Space viewerSpace);
			Orbit(Xr::Geometry::Space worldSpace, Xr::Geometry::Space viewerSpace, Xr::Geometry::Length radius);
			virtual ~Orbit();

			Xr::Geometry::Length GetRadius() const;

			void SetWorldSpace(Xr::Geometry::Space worldSpace);
			void SetViewerSpace(Xr::Geometry::Space viewerSpace);

			void SetMountedEntity(Entity *entity);
			void SetMountedEntity(std::shared_ptr<Entity> entity);

			void SetIsHandleEnabled(bool isHandleEnabled);
		private:
			Xr::Geometry::Length mRadius;

			uint16_t mHandleGrabCount;

			std::unique_ptr<Xr::SpatialAnchor> mTrackWorldXzAnchor;
			OrbitTrack *mTrackWorldXz;
			std::unique_ptr<Xr::SpatialAnchor> mTrackViewerXzAnchor;
			OrbitTrack *mTrackViewerXz;
			std::unique_ptr<Xr::SpatialAnchor> mTrackViewerYzAnchor;
			OrbitTrack *mTrackViewerYz;
			std::unique_ptr<Xr::SpatialAnchor> mHandleAnchor;
			OrbitHandle *mHandle;
			std::unique_ptr<OrbitMount> mMount;

			void SetRadius(Xr::Geometry::Length radius);
			void AddHandleGrab();
			void RemoveHandleGrab();
	};
}

#endif
