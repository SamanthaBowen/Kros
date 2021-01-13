#ifndef Kros_Sdk_Simulator_Viewers_DesktopViewer_hpp
#define Kros_Sdk_Simulator_Viewers_DesktopViewer_hpp

#include <iomanip>

#include <boost/qvm/vec.hpp>
#include <boost/units/systems/si/velocity.hpp>

#include <OgreFrameListener.h>
#include <OgreString.h>
#include <OgreWindowEventUtilities.h>

#include <OISEvents.h>
#include <OISInputManager.h>
#include <OISMouse.h>

#include <Kros/Aux/Clipboards/Clipboard.hpp>

#include <Kros/XrUi/Compositor.hpp>
#include <Kros/XrUi/SpatialAnchor.hpp>
#include <Kros/XrUi/Geolocation/Earth.hpp>
#include <Kros/XrUi/Input/OisKeyboard.hpp>

#include "Kros/Sdk/Simulator/Controllers/LeapMotionV2.hpp"
#include "Kros/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "SimulatorViewer.hpp"
#include "ArCameraSet.hpp"

namespace Ogre
{
	class Camera;
	class Viewport;
}

namespace Kros::XrUi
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

namespace Kros::Sdk::Simulator::Viewers
{
	class ArCamera;

	namespace detail
	{
		class HandGestureController;
	}

	//! \brief Viewer usable by traditional desktop input environments.
	class DesktopViewer :
		public SimulatorViewer,
		private Ogre::FrameListener, private OgreBites::WindowEventListener,
		private OIS::MouseListener
	{
		public:
			DesktopViewer
			(
				Ogre::RenderWindow *window,
				OIS::InputManager* inputManager,
				XrUi::Geolocation::Earth *earth,
				std::optional<RlCameraSet> &&rlCameraSet,
				const std::optional<Controllers::RemoteSkeletonAuthority> &remoteSkeletonAuthority = std::nullopt
			);
			virtual ~DesktopViewer() override;

			using Entity::SetPose;
			using Entity::SetPosition;
			using Entity::SetOrientation;

			virtual void Update() override;
			virtual Frequency GetArPossibleFramerate() override;
			virtual Frequency GetArActualFramerate() override;
			virtual Duration GetArLatency() override;

			// TODO: Replace with Aux.Input system.
			virtual const XrUi::Input::Skeletons::Skeleton *GetSkeleton() const override;

			std::shared_ptr<XrUi::Widgets::TextCaret> GetCaret();
		protected:
			virtual Mockups::Station *GetStation() override;
			virtual Mockups::Orbiting::Orbit *GetStationOrbit() override;
		private:
			enum class MouseMode
			{
				Freelook = 0,
				Cursor = 1,
			};

			std::unique_ptr<ArCameraSet> mArCameraSet;

			Ogre::RenderWindow *mWindow;
			std::unique_ptr<XrUi::View> mViewMono;
			XrUi::Compositor mCompositor;

			OIS::InputManager* mInputManager;
			OIS::Mouse* mMouse;

			std::unique_ptr<Cursor> mXrCursor;
			std::unique_ptr<Cursor> mXrCursorSecondaryGrab;
			std::unique_ptr<XrUi::Reference::HumanDummy> mXrDummy;

			std::shared_ptr<XrUi::Gestures::AbsolutePointing> mXrGesturePointing;
			std::shared_ptr<XrUi::Gestures::AbsoluteTouch> mXrGestureTouch;
			std::shared_ptr<XrUi::Gestures::AbsoluteGrab> mXrGestureGrabPrimary;
			std::shared_ptr<XrUi::Gestures::AbsoluteGrab> mXrGestureGrabSecondary;
			std::shared_ptr<XrUi::Gestures::AbsolutePush> mXrGesturePush;

			//std::unique_ptr<Controllers::LeapMotionV2> mSkeletonController;
			std::unique_ptr<Controllers::RemoteSkeletonController> mSkeletonController;
			std::unique_ptr<detail::HandGestureController> mHandGestures;

			std::shared_ptr<XrUi::Widgets::TextCaret> mXrCaret;

			MouseMode mXrMouseMode;
			boost::qvm::vec<int, 2> mXrMouseXYi;
			XrUi::Geometry::Length mXrMouseZ;

			std::unique_ptr<XrUi::SpatialAnchor> mStationOrbitAnchor;
			std::unique_ptr<Mockups::Orbiting::Orbit> mStationOrbit;
			std::unique_ptr<Mockups::Station> mStation;

			boost::units::quantity<boost::units::si::velocity> mTopSpeed;
			boost::units::quantity<boost::units::si::angular_velocity> mTopTwistSpeed;

			void SetMouseMode(MouseMode mouseMode);

			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;

			virtual bool frameStarted(const Ogre::FrameEvent& evt) override;
			virtual bool frameRenderingQueued(const Ogre::FrameEvent& evt) override;

			//virtual void windowMoved(Ogre::RenderWindow* rw) override;
			virtual void windowResized(Ogre::RenderWindow* rw) override;
			//virtual bool windowClosing(Ogre::RenderWindow* rw) override;
			virtual void windowClosed(Ogre::RenderWindow* rw) override;
			//virtual void windowFocusChange(Ogre::RenderWindow* rw) override;

			bool keyPressed(Aux::Input::Component<void> key);
			bool keyReleased(Aux::Input::Component<void> key);
			bool keyRepeated(Aux::Input::Component<void> key);
			void HandleCaretSelectKey();

			virtual bool mouseMoved(const OIS::MouseEvent &arg) override;
			virtual bool mousePressed(const OIS::MouseEvent &arg, OIS::MouseButtonID id) override;
			virtual bool mouseReleased(const OIS::MouseEvent &arg, OIS::MouseButtonID id) override;
	};
}

#endif
