#ifndef Unicorn_Sdk_Simulator_Viewers_DesktopViewer_hpp
#define Unicorn_Sdk_Simulator_Viewers_DesktopViewer_hpp

#include <iomanip>

#include <boost/qvm/vec.hpp>
#include <boost/units/systems/si/velocity.hpp>

#include <OgreFrameListener.h>
#include <OgreRectangle2D.h>
#include <OgreString.h>
#include <OgreWindowEventUtilities.h>

#include <OISEvents.h>
#include <OISInputManager.h>
#include <OISMouse.h>

#include <Unicorn/Aux/Clipboards/Clipboard.hpp>

#include <Unicorn/Xr/SpatialAnchor.hpp>
#include <Unicorn/Xr/Geolocation/Earth.hpp>
#include <Unicorn/Xr/Input/OisKeyboard.hpp>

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

	namespace Mockups::Orbiting
	{
		class Orbit;
	}
}

namespace Unicorn::Sdk::Simulator::Viewers
{
	class ArCamera;

	namespace detail
	{
		class HandGestureController;
	}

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
				Xr::Geolocation::Earth *earth,
				std::unique_ptr<ArCameraSet> arCameraSet = nullptr,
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

			std::shared_ptr<Xr::Widgets::TextCaret> GetCaret();
		protected:
			virtual Mockups::Station *GetStation() override;
		private:
			struct CompositorLayer;
			
			enum class MouseMode
			{
				Freelook = 0,
				Cursor = 1,
			};

			std::unique_ptr<ArCameraSet> mArCameraSet;

			Ogre::RenderWindow *mWindow;
			Xr::View *mViewMono;

			// TODO: Move to Xr::Compositor.
			Ogre::Viewport *mViewport;
			std::unique_ptr<Ogre::SceneManager> mCompositorScene;
			std::unique_ptr<Ogre::Rectangle2D> mCompositorRectangle;
			std::shared_ptr<Ogre::Material> mCompositorMaterial;
			Ogre::Camera *mCompositorCamera;
			std::vector<CompositorLayer> mCompositorLayers;

			OIS::InputManager* mInputManager;
			OIS::Mouse* mMouse;

			std::unique_ptr<Cursor> mXrCursor;
			std::unique_ptr<Cursor> mXrCursorSecondaryGrab;
			std::unique_ptr<Xr::Reference::HumanDummy> mXrDummy;

			std::shared_ptr<Xr::Gestures::AbsolutePointing> mXrGesturePointing;
			std::shared_ptr<Xr::Gestures::AbsoluteTouch> mXrGestureTouch;
			std::shared_ptr<Xr::Gestures::AbsoluteGrab> mXrGestureGrabPrimary;
			std::shared_ptr<Xr::Gestures::AbsoluteGrab> mXrGestureGrabSecondary;
			std::shared_ptr<Xr::Gestures::AbsolutePush> mXrGesturePush;

			//std::unique_ptr<Controllers::LeapMotionV2> mSkeletonController;
			std::unique_ptr<Controllers::RemoteSkeletonController> mSkeletonController;
			std::unique_ptr<detail::HandGestureController> mHandGestures;

			std::shared_ptr<Xr::Widgets::TextCaret> mXrCaret;

			MouseMode mXrMouseMode;
			boost::qvm::vec<int, 2> mXrMouseXYi;
			Xr::Geometry::Length mXrMouseZ;

			std::unique_ptr<Xr::SpatialAnchor> mStationOrbitAnchor;
			std::unique_ptr<Mockups::Orbiting::Orbit> mStationOrbit;
			std::unique_ptr<Mockups::Station> mStation;

			boost::units::quantity<boost::units::si::velocity> mTopSpeed;
			boost::units::quantity<boost::units::si::angular_velocity> mTopTwistSpeed;

			void SetMouseMode(MouseMode mouseMode);

			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;
			virtual void HandleLayerAdded(const std::shared_ptr<Xr::Layer> &layer) override;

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
