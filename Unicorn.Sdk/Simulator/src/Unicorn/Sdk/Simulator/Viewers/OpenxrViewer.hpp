#ifndef Unicorn_Sdk_Simulator_Viewers_OpenxrViewer_hpp
#define Unicorn_Sdk_Simulator_Viewers_OpenxrViewer_hpp

#include "SimulatorViewer.hpp"

#include "Unicorn/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"

namespace vr
{
	class IVRSystem;
	class IVRCompositor;
	struct Texture_t;
	struct VREvent_t;
}

namespace Unicorn::Sdk::Simulator::Viewers
{
	class ArCameraSet;

	namespace detail
	{
		class HandGestureController;
	}

	class OpenxrViewer :
		public SimulatorViewer
	{
		public:
			OpenxrViewer
			(
				Ogre::RenderWindow *monoWindow,
				Xr::Geolocation::Earth *earth,
				std::unique_ptr<ArCameraSet> arCameraSet,
				const std::optional<Controllers::RemoteSkeletonAuthority> &remoteSkeletonAuthority = std::nullopt
			);
			virtual ~OpenxrViewer() override;

			virtual void Update() override;
			virtual Frequency GetAverageFramerate() override;
			virtual Frequency GetArPossibleFramerate() override;
			virtual Frequency GetArActualFramerate() override;
			virtual Duration GetArLatency() override;
		private:
			struct Impl;

			// TODO: Switch to using OpenXR's projection layers for AR.
			std::unique_ptr<ArCameraSet> mArCameraSet;

			std::unique_ptr<Controllers::RemoteSkeletonController> mSkeletonController;
			std::unique_ptr<detail::HandGestureController> mHandGestures;

			std::unique_ptr<Impl> mImpl;

			void InitializeOpenxr(Ogre::RenderWindow *monoWindow);
			void InitializeOgre();
	};
}

#endif
