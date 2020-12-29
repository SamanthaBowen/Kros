#ifndef Unicorn_Sdk_Simulator_Viewers_OpenvrViewer_hpp
#define Unicorn_Sdk_Simulator_Viewers_OpenvrViewer_hpp

#ifdef UNICORN_WITH_OPENVR

#include <atomic>
#include <vector>

#include <Unicorn/Aux/Media/Video/StereoChannel.hpp>
#include <Unicorn/Xr/Geolocation/Earth.hpp>

#include "Unicorn/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "SimulatorViewer.hpp"
#include "ArCameraSet.hpp"

namespace vr
{
	class IVRSystem;
	class IVRCompositor;
	struct Texture_t;
	struct VREvent_t;
}

namespace Unicorn::Sdk::Simulator::Viewers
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
		public SimulatorViewer
	{
		friend class Openvr::OpenvrTrackedEntity;
		friend class Openvr::OpenvrController;
		friend class Openvr::OpenvrRenderModel;

		public:
			OpenvrViewer
			(
				Ogre::RenderWindow *monoWindow,
				Xr::Geolocation::Earth *earth,
				std::unique_ptr<ArCameraSet> arCameraSet,
				const std::optional<Controllers::RemoteSkeletonAuthority> &remoteSkeletonAuthority = std::nullopt
			);
			virtual ~OpenvrViewer() override;

			virtual void Update() override;
			virtual Frequency GetAverageFramerate() override;
			virtual Frequency GetArPossibleFramerate() override;
			virtual Frequency GetArActualFramerate() override;
			virtual Duration GetArLatency() override;
		private:
			std::unique_ptr<ArCameraSet> mArCameraSet;

			std::unique_ptr<Controllers::RemoteSkeletonController> mSkeletonController;
			std::unique_ptr<detail::HandGestureController> mHandGestures;

			vr::IVRSystem *mOpenvrSystem;
			vr::IVRCompositor *mOpenvrCompositor;
			std::unique_ptr<vr::Texture_t> mOpenvrTextureLeft;
			std::unique_ptr<vr::Texture_t> mOpenvrTextureRight;

			Ogre::TexturePtr mOgreTextureLeft;
			Ogre::TexturePtr mOgreTextureRight;
			Ogre::RenderTarget *mRenderTargetMono;
			Ogre::RenderTarget *mRenderTargetLeft;
			Ogre::RenderTarget *mRenderTargetRight;
			Ogre::Camera *mCameraMono;
			Ogre::Camera *mCameraLeft;
			Ogre::Camera *mCameraRight;
			std::unique_ptr<Ogre::Viewport> mViewportMono;
			Ogre::Viewport *mViewportLeft;
			Ogre::Viewport *mViewportRight;

			std::vector<std::unique_ptr<Openvr::OpenvrTrackedEntity>> mTrackedEntities;

			void InitializeOgre();

			void AddDevice(uint32_t index);
			void HandleOpenvrEvent(const vr::VREvent_t &event);

			void Render(Aux::Media::Video::StereoChannel stereoChannel);
	};
}

#endif // #ifdef UNICORN_WITH_OPENVR

#endif
