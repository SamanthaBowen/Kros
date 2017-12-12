#ifndef Unicorn_Xr_Viewers_OpenvrViewer_hpp
#define Unicorn_Xr_Viewers_OpenvrViewer_hpp

#include <atomic>

#include "Viewer.hpp"

namespace vr
{
	class IVRSystem;
	struct Texture_t;
}

namespace Unicorn
{
namespace Xr
{
	namespace Viewers
	{
		class OpenvrSimulatorViewer :
			public Viewer
		{
			public:
				OpenvrSimulatorViewer(Ogre::RenderWindow *monoWindow);
				virtual ~OpenvrSimulatorViewer() override;
			protected:
				virtual void HandleSceneChanged() override;
			private:
				vr::IVRSystem *mOpenvr;
				std::unique_ptr<vr::Texture_t> mOpenvrTextureLeft;
				std::unique_ptr<vr::Texture_t> mOpenvrTextureRight;

				Ogre::RenderWindow *mWindowMono;
				Ogre::Camera *mCameraMono;
				Ogre::Camera *mCameraLeft;
				Ogre::Camera *mCameraRight;

				void HandleThread();
		};
	}
}
}

#endif
