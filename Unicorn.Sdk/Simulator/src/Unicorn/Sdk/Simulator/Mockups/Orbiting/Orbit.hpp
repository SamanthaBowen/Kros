#ifndef Unicorn_Sdk_Simulator_Mockups_Orbiting_Orbit_hpp
#define Unicorn_Sdk_Simulator_Mockups_Orbiting_Orbit_hpp

#include <Unicorn/Xr/Entity.hpp>
#include <Unicorn/Xr/SpatialAnchor.hpp>

namespace Unicorn::Sdk::Simulator::Mockups::Orbiting
{
	class OrbitHandle;
	class OrbitTrack;

	class Orbit :
		public Xr::Entity
	{
		friend OrbitHandle;

		public:
			Orbit(Xr::Geometry::Space worldSpace, Xr::Geometry::Space viewerSpace, Xr::Geometry::Length radius);
			virtual ~Orbit();
		private:
			Xr::Geometry::Length mRadius;

			std::unique_ptr<Xr::SpatialAnchor> mHandleAnchor;
			OrbitHandle *mHandle;
			std::unique_ptr<Xr::SpatialAnchor> mTrackWorldXzAnchor;
			OrbitTrack *mTrackWorldXz;
			std::unique_ptr<Xr::SpatialAnchor> mTrackWorldYzAnchor;
			OrbitTrack *mTrackWorldYz;
			std::unique_ptr<Xr::SpatialAnchor> mTrackViewerXzAnchor;
			OrbitTrack *mTrackViewerXz;
			std::unique_ptr<Xr::SpatialAnchor> mTrackViewerYzAnchor;
			OrbitTrack *mTrackViewerYz;

			void SetRadius(Xr::Geometry::Length radius);
	};
}

#endif
