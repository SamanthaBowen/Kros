#ifndef Unicorn_Xr_Viewers_OpenvrViewer_hpp
#define Unicorn_Xr_Viewers_OpenvrViewer_hpp

#include <atomic>
#include <vector>

#include <Unicorn/Aux/Geolocation/Measurer.hpp>

#include "Unicorn/Xr/Geolocation/Earth.hpp"
#include "Unicorn/Xr/Input/TextController.hpp"

#include "Viewer.hpp"

namespace vr
{
	class IVRSystem;
	class IVRCompositor;
	struct Texture_t;
	struct VREvent_t;
}

namespace Unicorn
{
namespace Xr
{
namespace Viewers
{
	namespace Openvr
	{
		class OpenvrTrackedEntity;
		class OpenvrController;
		class OpenvrRenderModel;
	}

	class OpenvrSimulatorViewer :
		public Viewer
	{
		friend class Openvr::OpenvrTrackedEntity;
		friend class Openvr::OpenvrController;
		friend class Openvr::OpenvrRenderModel;

		public:
			OpenvrSimulatorViewer(Ogre::RenderWindow *monoWindow, const std::shared_ptr<Xr::Geolocation::Earth> &earth);
			virtual ~OpenvrSimulatorViewer() override;

			virtual void Update() override;
			virtual double GetAverageFps() override;

			virtual std::shared_ptr<Widgets::TextCaret> ConsiderCaret
			(
				const std::shared_ptr<Widgets::Features::TextFeatureBase> &target,
				const boost::qvm::vec<Geometry::Length, 3> &relativePosition
			) override;

			std::shared_ptr<Aux::Geolocation::Measurer> GetGeolocationMeasurer();
		protected:
			virtual void HandleSceneChanged() override;
		private:
			std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;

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
				std::shared_ptr<Input::TextController> mXrTextController;
			private:
				std::shared_ptr<Widgets::TextCaret> mXrCaret;

			void AddDevice(uint32_t index);
			void HandleOpenvrEvent(const vr::VREvent_t &event);
	};
}
}
}

#endif
