#ifndef Kros_Sdk_Simulator_Viewers_OpenxrViewer_hpp
#define Kros_Sdk_Simulator_Viewers_OpenxrViewer_hpp

#include <Kros/XrUi/Compositor.hpp>
#include <Kros/XrUi/SpatialAnchor.hpp>

#include <OgreWindowEventUtilities.h>

#include "Kros/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "SimulatorViewer.hpp"

namespace Kros::Sdk::Simulator::Mockups::Orbiting
{
	class Orbit;
}

namespace Kros::Sdk::Simulator::Viewers
{
	class ArCameraSet;

	namespace detail
	{
		class HandGestureController;
	}

	//! \brief VR Viewer implemented using Khronos' OpenXR API.
	class OpenxrViewer :
		public SimulatorViewer,
		private OgreBites::WindowEventListener
	{
		public:
			OpenxrViewer
			(
				Ogre::RenderWindow *monoWindow,
				XrUi::Geolocation::Earth *earth,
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
			virtual const XrUi::Input::Skeletons::Skeleton *GetSkeleton() const override;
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
			std::unique_ptr<XrUi::Compositor> mCompositor;
			Ogre::RenderWindow *mWindow;
			std::unique_ptr<XrUi::View> mViewDebug;

			std::unique_ptr<XrUi::SpatialAnchor> mStationOrbitAnchor;
			std::unique_ptr<Mockups::Orbiting::Orbit> mStationOrbit;
			std::unique_ptr<Mockups::Station> mStation;

			void InitializeOpenxr(Ogre::RenderWindow *monoWindow);
			void InitializeOgre();

			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;

			void HandleHandsMoved();

			virtual void windowResized(Ogre::RenderWindow* rw) override;
	};
}

#endif
