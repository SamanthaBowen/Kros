#ifndef Unicorn_Xr_XrSession_hpp
#define Unicorn_Xr_XrSession_hpp

#include <memory>
#include <iomanip>

#include <boost/qvm/vec.hpp>

#include <OgreString.h>
#include <OgreFrameListener.h>
#include <OgreWindowEventUtilities.h>

#include <OISEvents.h>
#include <OISInputManager.h>
#include <OISKeyboard.h>
#include <OISMouse.h>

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
	class Keyboard;
	class Mouse;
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

		class XrSession :
			private Ogre::FrameListener
		{
			public:
				XrSession();
				~XrSession();

				bool Run();
				void Stop();
			private:
				enum class MouseMode
				{
					Freelook = 0,
					Cursor = 1,
				};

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
