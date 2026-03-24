/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Sdk_Simulator_Viewers_DesktopViewer_hpp
#define Kros_Sdk_Simulator_Viewers_DesktopViewer_hpp

#include <iomanip>

#include <boost/qvm/vec.hpp>
#include <boost/units/systems/si/velocity.hpp>

#include <Kros/Aux/Clipboards/Clipboard.hpp>

#include <Kros/XrUi/detail/Sdl3/Sdl3Mouse.hpp>
#include <Kros/XrUi/Compositor.hpp>
#include <Kros/XrUi/SpatialAnchor.hpp>
#include <Kros/XrUi/detail/Sdl3/Sdl3Window.hpp>
#include <Kros/XrUi/Geolocation/Earth.hpp>

#include "Kros/Sdk/Simulator/Controllers/LeapMotionV2.hpp"
#include "Kros/Sdk/Simulator/Controllers/RemoteSkeletonController.hpp"
#include "SimulatorViewer.hpp"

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
		public SimulatorViewer
	{
		public:
			DesktopViewer
			(
				XrUi::detail::Sdl3Window* sdl3Window,
				Ogre::RenderWindow* ogreWindow,
				XrUi::Geolocation::Earth *earth,
				std::optional<RlCameraSet> &&rlCameraSet,
				std::function<std::unique_ptr<Controllers::SkeletonController> (SimulatorViewer*)> skeletonControllerFactory
			);
			virtual ~DesktopViewer() override;

			using Entity::SetPose;
			using Entity::SetPosition;
			using Entity::SetOrientation;

			virtual void Update() override;

			// TODO: Replace with Aux.Input system.
			virtual const XrUi::Input::Skeletons::Skeleton *GetSkeleton() const override;

			std::shared_ptr<XrUi::TextCaret> GetCaret();
		protected:
			virtual Mockups::Station* GetStation() override;
			virtual Mockups::Orbiting::Orbit* GetStationOrbit() const override;
		private:
			enum class MouseMode
			{
				Freelook = 0,
				Cursor = 1,
			};

			XrUi::detail::Sdl3Window* mSdl3Window;
			Ogre::RenderWindow* mOgreWindow;
			std::unique_ptr<XrUi::View> mViewMono;
			XrUi::Compositor mCompositor;

			std::shared_ptr<XrUi::detail::Sdl3Mouse> mMouseDefault;
			std::shared_ptr<XrUi::detail::Sdl3Mouse> mMouseReal;

			std::unique_ptr<Cursor> mXrCursor;
			std::unique_ptr<Cursor> mXrCursorSecondaryGrab;
			//std::unique_ptr<XrUi::Reference::HumanDummy> mXrDummy;

			std::shared_ptr<XrUi::Gestures::AbsolutePointing> mXrGesturePointing;
			std::shared_ptr<XrUi::Gestures::AbsoluteTouch> mXrGestureTouch;
			std::shared_ptr<XrUi::Gestures::AbsoluteGrab> mXrGestureGrabPrimary;
			std::shared_ptr<XrUi::Gestures::AbsoluteGrab> mXrGestureGrabSecondary;
			std::shared_ptr<XrUi::Gestures::AbsolutePush> mXrGesturePush;

			std::unique_ptr<detail::HandGestureController> mHandGestures;

			std::shared_ptr<XrUi::TextCaret> mXrCaret;

			MouseMode mXrMouseMode;
			boost::qvm::vec<double, 2> mXrMouseXY;
			boost::qvm::vec<double, 2> mXrMouseXYDelta;
			XrUi::Geometry::Length mXrMouseZ;

			std::unique_ptr<XrUi::SpatialAnchor> mStationOrbitAnchor;
			std::unique_ptr<Mockups::Orbiting::Orbit> mStationOrbit;
			std::unique_ptr<Mockups::Station> mStation;

			boost::units::quantity<boost::units::si::velocity> mTopSpeed;
			boost::units::quantity<boost::units::si::angular_velocity> mTopTwistSpeed;

			boost::signals2::scoped_connection mWindowResizedConnection;
			boost::signals2::scoped_connection mWindowClosedConnection;
			boost::signals2::scoped_connection mKeyboardKeyClickChangedConnection;
			boost::signals2::scoped_connection mMousePointerSignaledConnection;
			boost::signals2::scoped_connection mMouseScrollWheelVerticalSignaledConnection;
			boost::signals2::scoped_connection mMouseButtonClickChangedConnection;

			void SetMouseMode(MouseMode mouseMode);

			virtual void HandleParentChanged(Entity *oldParent, Entity *newParent) override;

			void HandleInput(Duration timeDelta);

			void HandleWindowResized();
			void HandleWindowClosed();

			void HandleKeyPressed(Aux::Input::Component<void> key);
			void HandleKeyReleased(Aux::Input::Component<void> key);
			void HandleCaretSelectKey();

			void HandleMouseCursorMoved(boost::qvm::vec<double, 2> cursor);
			void HandleMouseScrollVertical(double scrollVertical);
			void HandleMouseButtonPressed(Aux::Input::Component<void> mouseButton);
			void HandleMouseButtonReleased(Aux::Input::Component<void> mouseButton);
	};
}

#endif
