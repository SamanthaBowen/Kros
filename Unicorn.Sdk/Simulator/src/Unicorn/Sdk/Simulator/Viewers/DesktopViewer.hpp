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

#include <Unicorn/Xr/Geolocation/Earth.hpp>
#include <Unicorn/Xr/Input/TextController.hpp>

#include "Unicorn/Sdk/Simulator/Controllers/LeapMotionV2.hpp"
#include "Unicorn/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "SimulatorViewer.hpp"
#include "ArCameraSet.hpp"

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
		class ArCamera;

		namespace detail
		{
			class HandGestureController;
		}

		class DesktopViewer :
			public SimulatorViewer,
			private Ogre::FrameListener, private Ogre::WindowEventListener,
			private OIS::KeyListener, private OIS::MouseListener
		{
			public:
				DesktopViewer
				(
					Ogre::RenderWindow *window,
					OIS::InputManager* inputManager,
					Xr::Geolocation::Earth *earth,
					std::unique_ptr<ArCameraSet> arCameraSet = nullptr,
					const std::optional<Controllers::RemoteSkeletonAuthority> &remoteSkeletonAuthority = std::nullopt
				);
				virtual ~DesktopViewer() override;

				using Entity::SetPose;
				using Entity::SetPosition;
				using Entity::SetOrientation;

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

				std::shared_ptr<Xr::Widgets::TextCaret> GetCaret();
			private:
				enum class MouseMode
				{
					Freelook = 0,
					Cursor = 1,
				};

				std::unique_ptr<ArCameraSet> mArCameraSet;

				Ogre::RenderWindow *mWindow;
				Ogre::Camera *mCameraMono;
				std::unique_ptr<Ogre::Viewport> mViewportMono;

				OIS::InputManager* mInputManager;
				OIS::Keyboard* mKeyboard;
				OIS::Mouse* mMouse;

				std::unique_ptr<Cursor> mXrCursor;
				std::unique_ptr<Cursor> mXrCursorSecondaryGrab;
				std::unique_ptr<Xr::Reference::HumanDummy> mXrDummy;

				std::shared_ptr<Xr::Gestures::AbsolutePointing> mXrGesturePointing;
				std::shared_ptr<Xr::Gestures::AbsoluteTouch> mXrGestureTouch;
				std::shared_ptr<Xr::Gestures::AbsoluteGrab> mXrGestureGrabPrimary;
				std::shared_ptr<Xr::Gestures::AbsoluteGrab> mXrGestureGrabSecondary;
				std::shared_ptr<Xr::Gestures::AbsolutePush> mXrGesturePush;

			public: // TODO: Make private.
				// TODO: We can do this by having viewers be responsable their own a virtual keyboards.
				std::shared_ptr<Xr::Input::TextController> mXrTextController;
			private:
				//std::unique_ptr<Controllers::LeapMotionV2> mSkeletonController;
				std::unique_ptr<Controllers::RemoteSkeletonController> mSkeletonController;
				std::unique_ptr<detail::HandGestureController> mHandGestures;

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
