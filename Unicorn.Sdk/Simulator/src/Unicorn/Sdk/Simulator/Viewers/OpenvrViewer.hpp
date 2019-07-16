#ifndef Unicorn_Sdk_Simulator_Viewers_OpenvrViewer_hpp
#define Unicorn_Sdk_Simulator_Viewers_OpenvrViewer_hpp

#include <atomic>
#include <vector>

#include <Unicorn/Xr/Geolocation/Earth.hpp>
#include <Unicorn/Xr/Input/TextController.hpp>

#include "Unicorn/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "SimulatorViewer.hpp"
#include "ArCameraSet.hpp"
#include "StereoChannel.hpp"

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
			virtual double GetAverageFps() override;
			virtual double GetArPossibleFps() override;
			virtual double GetArActualFps() override;
			virtual Duration GetArLatency() override;

			virtual std::shared_ptr<Xr::Widgets::TextCaret> ConsiderCaret
			(
				Xr::Widgets::Features::TextFeatureBase *target,
				const boost::qvm::vec<Xr::Geometry::Length, 3> &relativePosition
			) override;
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

			public: // TODO: Make private.
				std::shared_ptr<Xr::Input::TextController> mXrTextController;
			private:
				std::shared_ptr<Xr::Widgets::TextCaret> mXrCaret;

			void InitializeOgre();

			void AddDevice(uint32_t index);
			void HandleOpenvrEvent(const vr::VREvent_t &event);

			void Render(StereoChannel stereoChannel);
	};
}

#endif
