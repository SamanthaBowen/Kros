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

#include "OgreBorderPanelOverlayElement.h"
#include "OgreOverlay.h"
#include "OgreOverlayContainer.h"
#include "OgreOverlayManager.h"
#include "OgreTextAreaOverlayElement.h"
#include "OgreFont.h"
#include "OgreFontManager.h"
#include <SdkTrays.h>
#include <SdkCameraMan.h>

namespace Ogre
{
	class Root;
	class RenderWindow;
	class SceneManager;
	class OverlaySystem;
	class Camera;
}

namespace OIS
{
	class InputManager;
	class Keyboard;
	class Mouse;
}

namespace OgreBites
{
	class SdkCameraMan;
	class SdkTrayManager;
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

		class XrSession :
			private Ogre::WindowEventListener, private Ogre::FrameListener,
			private OIS::KeyListener, private OIS::MouseListener,
			private OgreBites::SdkTrayListener
		{
			public:
				XrSession();
				~XrSession();

				bool Run();
			private:
				enum class MouseMode
				{
					Freelook = 0,
					Cursor = 1,
				};

				std::shared_ptr<Root> mXrRoot;
				std::shared_ptr<Gestures::AbsolutePointing> mXrGesturePointing;
				std::shared_ptr<Gestures::AbsoluteTouch> mXrGestureTouch;
				std::shared_ptr<Gestures::AbsoluteGrab> mXrGestureGrab;
				std::shared_ptr<Cursor> mXrCursor;
				MouseMode mXrMouseMode;
				boost::qvm::vec<int, 2> mXrMouseXYi;
				double mXrMouseZ;

				std::unique_ptr<Ogre::Root> mOgreRoot;
				Ogre::String mConfigResources;
				Ogre::String mConfigPlugins;
				Ogre::RenderWindow *mWindow;
				Ogre::SceneManager *mSceneManager;
				std::unique_ptr<Ogre::OverlaySystem> mOverlaySystem;
				Ogre::Camera *mCamera;
				std::unique_ptr<OgreBites::SdkCameraMan> mCameraMan;
				OgreBites::InputContext mInputContext;
				std::unique_ptr<OgreBites::SdkTrayManager> mTrayManager;

				OIS::InputManager* mInputManager;
				OIS::Mouse* mMouse;
				OIS::Keyboard* mKeyboard;

				bool mShutdown;

				bool SetupOgreAndOis();
				bool SetupXr();

				void SetMouseMode(MouseMode mouseMode);

				//virtual void windowMoved(Ogre::RenderWindow* rw) override;
				virtual void windowResized(Ogre::RenderWindow* rw) override;
				//virtual bool windowClosing(Ogre::RenderWindow* rw) override;
				virtual void windowClosed(Ogre::RenderWindow* rw) override;
				//virtual void windowFocusChange(Ogre::RenderWindow* rw) override;

				virtual bool frameStarted(const Ogre::FrameEvent& evt) override;
				virtual bool frameRenderingQueued(const Ogre::FrameEvent& evt) override;

				virtual bool keyPressed(const OIS::KeyEvent &arg) override;
				virtual bool keyReleased(const OIS::KeyEvent &arg) override;

				virtual bool mouseMoved(const OIS::MouseEvent &arg) override;
				virtual bool mousePressed(const OIS::MouseEvent &arg, OIS::MouseButtonID id) override;
				virtual bool mouseReleased(const OIS::MouseEvent &arg, OIS::MouseButtonID id) override;
		};
	}
}

#endif
