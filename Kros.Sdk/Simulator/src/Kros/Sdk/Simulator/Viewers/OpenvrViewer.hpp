#ifndef Kros_Sdk_Simulator_Viewers_OpenvrViewer_hpp
#define Kros_Sdk_Simulator_Viewers_OpenvrViewer_hpp

#ifdef KROS_WITH_OPENVR

#include <atomic>
#include <vector>

#include <OgreWindowEventUtilities.h>

#include <openvr.h>

#include <Kros/XrUi/Compositor.hpp>
#include <Kros/XrUi/Geolocation/Earth.hpp>

#include "Kros/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "SimulatorViewer.hpp"
#include "ArCameraSet.hpp"

namespace vr
{
	class IVRSystem;
	class IVRCompositor;
	struct Texture_t;
	struct VREvent_t;
}

namespace Kros::Sdk::Simulator::Viewers
{
	class ArCamera;

	namespace detail
	{
		class HandGestureController;
	}

	namespace Openvr
	{
		class OpenvrTrackedEntity;
		class OpenvrController;
		class OpenvrRenderModel;
	}

	/*!
		\brief VR Viewer implemented using the OpenVR API, which is the API of SteamVR.

		Although this still works with simple UI elements, this does not currently support any Layers.
	*/
	class OpenvrViewer :
		public SimulatorViewer,
		private OgreBites::WindowEventListener
	{
		friend class Openvr::OpenvrTrackedEntity;
		friend class Openvr::OpenvrController;
		friend class Openvr::OpenvrRenderModel;

		public:
			OpenvrViewer
			(
				Ogre::RenderWindow *monoWindow,
				XrUi::Geolocation::Earth *earth,
				std::optional<RlCameraSet> &&rlCameraSet,
				std::function<std::unique_ptr<Controllers::SkeletonController> (SimulatorViewer*)> skeletonControllerFactory
			);
			virtual ~OpenvrViewer() override;

			virtual void Update() override;
			virtual Frequency GetAverageFramerate() override;
		private:
			class Impl;

			// TODO: Remove old ArCameraSet-related code.
			std::unique_ptr<ArCameraSet> mArCameraSet;

			std::unique_ptr<detail::HandGestureController> mHandGestures;
			std::unique_ptr<Impl> mImpl;
			std::unique_ptr<XrUi::View> mViewDebug;
			Ogre::RenderWindow *mWindow;
			std::unique_ptr<XrUi::Compositor> mCompositor;

			std::vector<std::unique_ptr<Openvr::OpenvrTrackedEntity>> mTrackedEntities;

			// TODO: Station

			vr::IVRSystem *GetOpenvrSystem();

			void InitializeOpenvr();

			void AddDevice(uint32_t index);
			void HandleOpenvrEvent(const vr::VREvent_t &event);

			virtual void windowResized(Ogre::RenderWindow* rw) override;
	};
}

#endif // #ifdef KROS_WITH_OPENVR

#endif
