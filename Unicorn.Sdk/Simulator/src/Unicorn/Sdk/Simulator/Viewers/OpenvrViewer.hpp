#ifndef Unicorn_Sdk_Simulator_Viewers_OpenvrViewer_hpp
#define Unicorn_Sdk_Simulator_Viewers_OpenvrViewer_hpp

#include <atomic>
#include <vector>

#include <Unicorn/Xr/Geolocation/Earth.hpp>
#include <Unicorn/Xr/Input/TextController.hpp>

#include "Viewer.hpp"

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

	namespace Openvr
	{
		class OpenvrTrackedEntity;
		class OpenvrController;
		class OpenvrRenderModel;
	}

	class OpenvrViewer :
		public Viewers::Viewer
	{
		friend class Openvr::OpenvrTrackedEntity;
		friend class Openvr::OpenvrController;
		friend class Openvr::OpenvrRenderModel;

		public:
			OpenvrViewer(Ogre::RenderWindow *monoWindow, const std::shared_ptr<Xr::Geolocation::Earth> &earth, const Utils::Text::utf8 &arCameraPath);
			virtual ~OpenvrViewer() override;

			virtual void Update() override;
			virtual double GetAverageFps() override;

			virtual std::shared_ptr<Xr::Widgets::TextCaret> ConsiderCaret
			(
				const std::shared_ptr<Xr::Widgets::Features::TextFeatureBase> &target,
				const boost::qvm::vec<Xr::Geometry::Length, 3> &relativePosition
			) override;
		private:
			std::shared_ptr<ArCamera> mArCameraMono;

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

			std::vector<std::shared_ptr<Openvr::OpenvrTrackedEntity>> mTrackedEntities;

			public: // TODO: Make private.
				std::shared_ptr<Xr::Input::TextController> mXrTextController;
			private:
				std::shared_ptr<Xr::Widgets::TextCaret> mXrCaret;

			void InitializeOgre();

			void AddDevice(uint32_t index);
			void HandleOpenvrEvent(const vr::VREvent_t &event);
	};
}

#endif
