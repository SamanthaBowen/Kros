#ifndef Unicorn_Sdk_Simulator_Viewers_OpenxrViewer_hpp
#define Unicorn_Sdk_Simulator_Viewers_OpenxrViewer_hpp

#include <Unicorn/Xr/Compositor.hpp>
#include <Unicorn/Xr/SpatialAnchor.hpp>

#include "Unicorn/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "SimulatorViewer.hpp"

namespace Unicorn::Sdk::Simulator::Mockups::Orbiting
{
	class Orbit;
}

namespace Unicorn::Sdk::Simulator::Viewers
{
	class ArCameraSet;

	namespace detail
	{
		class HandGestureController;
	}

	//! \brief VR Viewer implemented using Khronos' OpenXR API.
	class OpenxrViewer :
		public SimulatorViewer
	{
		public:
			OpenxrViewer
			(
				Ogre::RenderWindow *monoWindow,
				Xr::Geolocation::Earth *earth,
				std::optional<RlCameraSet> &&rlCameraSet,
				const std::optional<Controllers::RemoteSkeletonAuthority> &remoteSkeletonAuthority = std::nullopt
			);
			virtual ~OpenxrViewer() override;

			virtual void Update() override;
			virtual Frequency GetAverageFramerate() override;
			virtual Frequency GetArPossibleFramerate() override;
			virtual Frequency GetArActualFramerate() override;
			virtual Duration GetArLatency() override;

			// TODO: Replace with Aux.Input system.
			virtual const Xr::Input::Skeletons::Skeleton *GetSkeleton() const override;
		protected:
			virtual Mockups::Station *GetStation() override;
			virtual Mockups::Orbiting::Orbit *GetStationOrbit() override;
		private:
			struct Impl;

			// TODO: Remove old ArCameraSet-related code.
			std::unique_ptr<ArCameraSet> mArCameraSet;

			std::unique_ptr<Controllers::RemoteSkeletonController> mSkeletonController;
			std::unique_ptr<detail::HandGestureController> mHandGestures;
			boost::signals2::scoped_connection mHandLeftPalmMovedConnection;
			boost::signals2::scoped_connection mHandRightPalmMovedConnection;

			std::unique_ptr<Impl> mImpl;
			// TODO: Use OpenXR's projection layers instead of Compositor.
			std::unique_ptr<Xr::Compositor> mCompositor;

			std::unique_ptr<Xr::SpatialAnchor> mStationOrbitAnchor;
			std::unique_ptr<Mockups::Orbiting::Orbit> mStationOrbit;
			std::unique_ptr<Mockups::Station> mStation;

			void InitializeOpenxr(Ogre::RenderWindow *monoWindow);
			void InitializeOgre();

			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;

			void HandleHandsMoved();
	};
}

#endif
