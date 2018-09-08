#ifndef Unicorn_Xr_XrSession_hpp
#define Unicorn_Xr_XrSession_hpp

#include <atomic>
#include <future>
#include <memory>
#include <mutex>
#include <thread>

#include <boost/qvm/vec.hpp>

#include <OgreString.h>
#include <OgreFrameListener.h>
#include <OgreRenderObjectListener.h>

#include <Unicorn/Utils/locked_ptr.hpp>

#include "Geolocation/Earth.hpp"

namespace Ogre
{
	class Root;
	class RenderWindow;
	class SceneManager;
	class FontManager;
	class Camera;
}

namespace OIS
{
	class InputManager;
}

namespace Unicorn::Xr
{
	class Entity;
	class Root;
	class Cursor;

	namespace Gestures
	{
		class AbsolutePointing;
		class AbsoluteTouch;
		class AbsoluteGrab;
	}

	namespace Viewers
	{
		class Viewer;
	}

	/*!
		\brief A Unicorn Session where an XR interface is provided.
	*/
	class XrSession :
		private Ogre::FrameListener, private Ogre::RenderObjectListener
	{
		friend Xr::Entity;
		friend Xr::Root;

		public:
			static XrSession &GetInstance();

			XrSession();
			~XrSession();

			/*!
				\brief Enter a loop that will run until the session is stopped.
			*/
			bool Run();

			/*!
				\brief Stop the session's execution loop.
			*/
			void Stop();
		private:
			static XrSession *sInstance;

			std::recursive_mutex mOgreMutex;
			std::unique_ptr<Ogre::Root> mOgreRoot;
			Ogre::String mConfigResources;
			Ogre::String mConfigPlugins;
			Ogre::RenderWindow *mWindow;
			Ogre::SceneManager *mSceneManager;
			std::unique_ptr<Ogre::FontManager> mFontManager;

			OIS::InputManager* mInputManager;

			std::shared_ptr<Xr::Geolocation::Earth> mEarth;
			std::shared_ptr<Viewers::Viewer> mXrViewer;
			std::shared_ptr<Root> mXrRoot;

			std::thread mThreadOgre;
			std::atomic_bool mShutdown;

			bool SetupOgreAndOis();
			bool SetupXr();

			void RunOgre(std::promise<bool> &&promise);
			bool RunOgre();

			Utils::locked_ptr<Ogre::SceneManager> GetOgreSceneManager();

			virtual bool frameStarted(const Ogre::FrameEvent& evt) override;
			virtual bool frameRenderingQueued(const Ogre::FrameEvent& evt) override;

			virtual void notifyRenderSingleObject
			(
				Ogre::Renderable *renderable,
				const Ogre::Pass *pass,
				const Ogre::AutoParamDataSource *source,
				const Ogre::LightList *lightList,
				bool suppressRenderStateChanges
			) override;
	};
}

#endif
