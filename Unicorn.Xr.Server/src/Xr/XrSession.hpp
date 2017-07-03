#ifndef Unicorn_Xr_XrSession_hpp
#define Unicorn_Xr_XrSession_hpp

#include <memory>

#include <boost/qvm/vec.hpp>

#include <OgreString.h>
#include <OgreFrameListener.h>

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

namespace Unicorn
{
	namespace Xr
	{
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
			class SimulatorViewer;
		}

		/*!
			\brief A Unicorn Session where an XR interface is provided.
		*/
		class XrSession :
			private Ogre::FrameListener
		{
			public:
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
				std::shared_ptr<Viewers::SimulatorViewer> mXrViewer;
				std::shared_ptr<Root> mXrRoot;

				std::unique_ptr<Ogre::Root> mOgreRoot;
				Ogre::String mConfigResources;
				Ogre::String mConfigPlugins;
				Ogre::RenderWindow *mWindow;
				Ogre::SceneManager *mSceneManager;
				std::unique_ptr<Ogre::FontManager> mFontManager;

				OIS::InputManager* mInputManager;

				bool mShutdown;

				bool SetupOgreAndOis();
				bool SetupXr();

				virtual bool frameStarted(const Ogre::FrameEvent& evt) override;
				virtual bool frameRenderingQueued(const Ogre::FrameEvent& evt) override;
		};
	}
}

#endif
