#ifndef Unicorn_Sdk_Simulator_Viewers_DesktopViewer_hpp
#define Unicorn_Sdk_Simulator_Viewers_DesktopViewer_hpp

#include <iomanip>

#include <boost/qvm/vec.hpp>
#include <boost/units/systems/si/velocity.hpp>

#include <OgreFrameListener.h>
#include <OgreString.h>
#include <OgreWindowEventUtilities.h>

#include <OISEvents.h>
#include <OISInputManager.h>
#include <OISKeyboard.h>
#include <OISMouse.h>

#include <Unicorn/Aux/Clipboards/Clipboard.hpp>
#include <Unicorn/Aux/Geolocation/Measurer.hpp>

#include <Unicorn/Xr/Geolocation/Earth.hpp>
#include <Unicorn/Xr/Input/TextController.hpp>

#include "Viewer.hpp"

namespace Ogre
{
	class Camera;
	class Viewport;
}

namespace Unicorn::Xr
{
	namespace Gestures
	{
		class AbsolutePointing;
		class AbsoluteTouch;
		class AbsoluteGrab;
		class AbsolutePush;
	}

	namespace Reference
	{
		class HumanDummy;
	}
}

namespace Unicorn::Sdk::Simulator
{
	class Cursor;

	namespace Viewers
	{
		class SimulatorViewer :
			public Viewers::Viewer,
			private Ogre::FrameListener, private Ogre::WindowEventListener,
			private OIS::KeyListener, private OIS::MouseListener
		{
			public:
				SimulatorViewer(Ogre::RenderWindow *window, OIS::InputManager* inputManager, const std::shared_ptr<Xr::Geolocation::Earth> &earth);
				virtual ~SimulatorViewer() override;

				using Entity::SetPose;
				using Entity::SetPosition;
				using Entity::SetOrientation;

				virtual void Update() override;
				virtual double GetAverageFps() override;

				virtual std::shared_ptr<Xr::Widgets::TextCaret> ConsiderCaret
				(
					const std::shared_ptr<Xr::Widgets::Features::TextFeatureBase> &target,
					const boost::qvm::vec<Xr::Geometry::Length, 3> &relativePosition
				) override;

				std::shared_ptr<Xr::Widgets::TextCaret> GetCaret();

				std::shared_ptr<Aux::Geolocation::Measurer> GetGeolocationMeasurer();
			private:
				enum class MouseMode
				{
					Freelook = 0,
					Cursor = 1,
				};

				std::shared_ptr<Aux::Geolocation::Measurer> mGeolocationMeasurer;

				Ogre::RenderWindow *mWindow;
				Ogre::Camera *mCameraMono;
				std::unique_ptr<Ogre::Viewport> mViewportMono;

				OIS::InputManager* mInputManager;
				OIS::Keyboard* mKeyboard;
				OIS::Mouse* mMouse;

				std::shared_ptr<Cursor> mXrCursor;
				std::shared_ptr<Cursor> mXrCursorSecondaryGrab;
				std::shared_ptr<Xr::Reference::HumanDummy> mXrDummy;

				std::shared_ptr<Xr::Gestures::AbsolutePointing> mXrGesturePointing;
				std::shared_ptr<Xr::Gestures::AbsoluteTouch> mXrGestureTouch;
				std::shared_ptr<Xr::Gestures::AbsoluteGrab> mXrGestureGrabPrimary;
				std::shared_ptr<Xr::Gestures::AbsoluteGrab> mXrGestureGrabSecondary;
				std::shared_ptr<Xr::Gestures::AbsolutePush> mXrGesturePush;

			public: // TODO: Make private.
				// TODO: We can do this by having viewers be responsable their own a virtual keyboards.
				std::shared_ptr<Xr::Input::TextController> mXrTextController;
			private:
				std::shared_ptr<Xr::Widgets::TextCaret> mXrCaret;

				MouseMode mXrMouseMode;
				boost::qvm::vec<int, 2> mXrMouseXYi;
				Xr::Geometry::Length mXrMouseZ;

				boost::units::quantity<boost::units::si::velocity> mTopSpeed;

				Aux::Clipboards::Clipboard mClipboard;

				void InitializeOgre();

				void SetMouseMode(MouseMode mouseMode);

				virtual bool frameStarted(const Ogre::FrameEvent& evt) override;
				virtual bool frameRenderingQueued(const Ogre::FrameEvent& evt) override;

				//virtual void windowMoved(Ogre::RenderWindow* rw) override;
				virtual void windowResized(Ogre::RenderWindow* rw) override;
				//virtual bool windowClosing(Ogre::RenderWindow* rw) override;
				virtual void windowClosed(Ogre::RenderWindow* rw) override;
				//virtual void windowFocusChange(Ogre::RenderWindow* rw) override;

				virtual bool keyPressed(const OIS::KeyEvent &arg) override;
				virtual bool keyReleased(const OIS::KeyEvent &arg) override;
				virtual bool keyRepeated(const OIS::KeyEvent &arg) override;
				void HandleCaretActionKey(const OIS::KeyEvent &arg);
				void HandleCaretSelectKey();

				virtual bool mouseMoved(const OIS::MouseEvent &arg) override;
				virtual bool mousePressed(const OIS::MouseEvent &arg, OIS::MouseButtonID id) override;
				virtual bool mouseReleased(const OIS::MouseEvent &arg, OIS::MouseButtonID id) override;
		};
	}
}

#endif
