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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "DesktopViewer.hpp"

#include <boost/algorithm/clamp.hpp>
#include <boost/qvm/vec_mat_operations.hpp>
#include <boost/units/systems/si/time.hpp>

#include <OgreRenderWindow.h>
#include <OgreRoot.h>
#include <OgreSceneNode.h>

#include <Kros/Utils/Math/Constants.hpp>

#include <Kros/Aux/Geolocation/Measurers/FixedMeasurer.hpp>
#include <Kros/Aux/Input/Components/Generic.hpp>
#include <Kros/Aux/Input/Components/Keyboard.hpp>
#include <Kros/Aux/Input/Components/Mouse.hpp>

#include <Kros/XrUi/Root.hpp>
#include <Kros/XrUi/XrUiSession.hpp>

#include <Kros/XrUi/detail/Sdl3/Sdl3MouseProvider.hpp>

#include <Kros/XrUi/Geolocation/EarthView.hpp>
#include <Kros/XrUi/Geolocation/TrackedEntityMeasurer.hpp>

#include <Kros/XrUi/Gestures/Pointing.hpp>
#include <Kros/XrUi/Gestures/Touch.hpp>
#include <Kros/XrUi/Gestures/Grab.hpp>
#include <Kros/XrUi/Gestures/Push.hpp>

#include <Kros/XrUi/Input/Components/Sdl3.hpp>
#include <Kros/XrUi/Input/SkeletonOverlays/SkeletonOverlay.hpp>

#include <Kros/XrUi/Reference/HumanScale.hpp>
#include <Kros/XrUi/Reference/HumanDummy.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

#include <Kros/XrUi/TextCaret.hpp>

#include "Kros/Sdk/Simulator/Cursor.hpp"
#include "Kros/Sdk/Simulator/Mockups/Orbiting/Orbit.hpp"
#include "Kros/Sdk/Simulator/Viewers/detail/HandGestureController.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::algorithm;
using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::Utils::Geometry;
using namespace Kros::Utils::Math;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Clipboards;
using namespace Kros::Aux::Geolocation;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Components;
using namespace Kros::Aux::Media;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::Geolocation;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Input;
using namespace Kros::XrUi::Input::Components;
using namespace Kros::XrUi::Input::Skeletons;
using namespace Kros::XrUi::Input::SkeletonOverlays;
using namespace Kros::XrUi::Layers;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator;
using namespace Kros::Sdk::Simulator::Controllers;
using namespace Kros::Sdk::Simulator::Mockups;
using namespace Kros::Sdk::Simulator::Mockups::Orbiting;
using namespace Kros::Sdk::Simulator::Viewers;
using namespace Kros::Sdk::Simulator::Viewers::detail;

namespace
{
	constexpr auto cTouchRadius = 0.0*cm;
}

DesktopViewer::DesktopViewer
(
	Sdl3Window* sdl3Window,
	Ogre::RenderWindow* ogreWindow,
	Earth* earth,
	optional<RlCameraSet> &&rlCameraSet,
	function<unique_ptr<SkeletonController> (SimulatorViewer*)> skeletonControllerFactory
) :
	SimulatorViewer
	(
		"Desktop Simulator Viewer", earth, move(rlCameraSet),
		move(skeletonControllerFactory)
	),
	mSdl3Window(move(sdl3Window)),
	mOgreWindow(ogreWindow),
	mXrCursor(AddChildUnowned(make_unique<Cursor>())),
	mXrCursorSecondaryGrab(make_unique<Cursor>()),
	//mXrDummy(make_unique<Reference::HumanDummy>()),
	mXrGesturePointing
	(
		make_shared<Gestures::AbsolutePointing>(this, GetSpace())
	),
	mXrGestureTouch
	(
		make_shared<Gestures::AbsoluteTouch>(this, GetSpace())
	),
	mXrMouseMode(MouseMode::Cursor),
	mXrMouseXYDelta(zero_vec<double, 2>()),
	mXrMouseZ(Reference::Human::ThumbTipReach::cFemale5p),
	mTopSpeed(0.5 * si::meters_per_second),
	//mTopSpeed(10 * si::meters_per_second),
	mTopTwistSpeed(tau * si::radians_per_second),
	mStationOrbitAnchor(nullptr),
	mStationOrbit(nullptr),
	mStation(make_unique<Station>(this))
{
	mOgreWindow->setAutoUpdated(false);
	mOgreWindow->removeAllViewports();

	mKeyboardKeyClickChangedConnection =
		mKeyboard->AddKeyClickChangedHandler
		(
			[this](const auto key, const auto oldValue, const auto newValue)
			{
				if (newValue)
					HandleKeyPressed(key);
				else
					HandleKeyReleased(key);
			}
		);

	mMouseDefault = Sdl3MouseProvider::GetInstance()->GetControllers().at(0);
	mMouseReal = Sdl3MouseProvider::GetInstance()->GetControllers().at(1);
	mSdl3Window->SetGrabsMouse(false);
	Sdl3Mouse::SetCursorIsVisible(true);
	
	mMousePointerSignaledConnection =
		mMouseReal->Access(Aux::Input::Components::Mouse::Pointer)->AddSignaledHandler
		(
			bind(&DesktopViewer::HandleMouseCursorMoved, this, _1)
		);

	mMouseScrollWheelVerticalSignaledConnection =
		mMouseDefault->Access(Aux::Input::Components::Mouse::ScrollWheelVertical)->AddSignaledHandler
		(
			bind(&DesktopViewer::HandleMouseScrollVertical, this, _1)
		);

	mMouseButtonClickChangedConnection =
		mMouseDefault->AddButtonClickChangedHandler
		(
			[this](const auto key, const auto oldValue, const auto newValue)
			{
				if (newValue)
					HandleMouseButtonPressed(key);
				else
					HandleMouseButtonReleased(key);
			}
		);

	mViewMono = AddView(Video::StereoChannel::Center, GetSpace());

	// HACK: Pretend memory managing mOgreWindow is unnecessary.
	mCompositor.SetViewRenderTarget(mViewMono.get(), shared_ptr<Ogre::RenderTarget>(mOgreWindow, [](auto ptr) {}));

	mWindowResizedConnection = mSdl3Window->ConnectSizeInPixelsChangedHandler(bind(&DesktopViewer::HandleWindowResized, this));
	mWindowClosedConnection = mSdl3Window->ConnectDestroyedHandler(bind(&DesktopViewer::HandleWindowClosed, this));

	HandleWindowResized();

	//if (remoteSkeletonAuthority)
	//	mSkeletonController = CreateSkeletonController(*remoteSkeletonAuthority);

	if (mSkeletonController)
	{
		mSkeletonController->SetOrigin(GetSpace().OffsetBy(Pose(0.0*m, 0.0*m, -0.5*Human::ThumbTipReach::cRoughAvg)));
		AddChild(make_unique<SkeletonOverlay>(&mSkeletonController->GetSkeleton()));
		mHandGestures = make_unique<HandGestureController>(this, &mSkeletonController->GetSkeleton());
	}
}

DesktopViewer::~DesktopViewer()
{
	if (mOgreWindow)
	{
		HandleWindowClosed();
		mOgreWindow->destroy();
	}
}

void DesktopViewer::Update()
{
	const auto timeDelta = GetDurationOfLastFrame();

	if (timeDelta.value() < numeric_limits<double>::infinity())
		HandleInput(timeDelta);

	if (mSkeletonController)
		mSkeletonController->Update();

	mCompositor.Render(Render());
}

const Skeleton *DesktopViewer::GetSkeleton() const
{
	if (mSkeletonController)
		return &mSkeletonController->GetSkeleton();
	else
		return nullptr;
}

Station* DesktopViewer::GetStation()
{
	return mStation.get();
}

Orbit* DesktopViewer::GetStationOrbit() const
{
	return mStationOrbit.get();
}

shared_ptr<TextCaret> DesktopViewer::GetCaret()
{
	return mXrCaret;
}

void DesktopViewer::SetMouseMode(MouseMode mouseMode)
{
	mXrMouseMode = mouseMode;

	switch (mouseMode)
	{
		case MouseMode::Freelook:
			mSdl3Window->SetIsRelativeMouseModeEnabled(true);
			//mSdl3Window->SetGrabsMouse(true);
			//Sdl3Mouse::SetCursorIsVisible(false);
			break;
		case MouseMode::Cursor:
			Sdl3Mouse::SetCursorPositionInWindow(mSdl3Window, mXrMouseXY);
			mSdl3Window->SetIsRelativeMouseModeEnabled(false);
			//mSdl3Window->SetGrabsMouse(false);
			//Sdl3Mouse::SetCursorIsVisible(true);
			break;
	}
}

void DesktopViewer::HandleParentChanged(Entity *oldParent, Entity *newParent)
{
	if (newParent)
	{
		auto viewerSpace = GetSpace();
		auto worldSpace = newParent->GetSpace();

		mStationOrbitAnchor = make_unique<SpatialAnchor>(viewerSpace, worldSpace);
		//mStationOrbitAnchor = make_unique<SpatialAnchor>(worldSpace, worldSpace);
		mStationOrbit = make_unique<Orbit>(worldSpace, viewerSpace);

		mStationOrbitAnchor->SetInnerEntity(mStationOrbit.get());
		mStationOrbit->SetMountedEntity(mStation.get());
		AddChild(mStationOrbitAnchor.get());
	}
	else
	{
		mStationOrbitAnchor = nullptr;
		mStationOrbit = nullptr;
	}
}

void DesktopViewer::HandleInput(Duration timeDelta)
{
	vec<double, 3> positionDeltaDir = { 0, 0, 0 };

	if (mKeyboard->Access(Keyboard::Num4 / Generic::Click)->GetValue())
		X(positionDeltaDir) -= 1;
	if (mKeyboard->Access(Keyboard::Num6 / Generic::Click)->GetValue())
		X(positionDeltaDir) += 1;
	if (mKeyboard->Access(Keyboard::Num8 / Generic::Click)->GetValue())
		Z(positionDeltaDir) -= 1;
	if
	(
		mKeyboard->Access(Keyboard::Num5 / Generic::Click)->GetValue() or
		mKeyboard->Access(Keyboard::Num2 / Generic::Click)->GetValue()
	)
		Z(positionDeltaDir) += 1;
	if (mKeyboard->Access(Keyboard::Num1 / Generic::Click)->GetValue())
		Y(positionDeltaDir) -= 1;
	if (mKeyboard->Access(Keyboard::Num9 / Generic::Click)->GetValue())
		Y(positionDeltaDir) += 1;

	if (mag_sqr(positionDeltaDir) != 0)
		normalize(positionDeltaDir);

	auto oldPose = GetPose();

	vec<Length, 3> positionDelta = oldPose.Orientation * (timeDelta * mTopSpeed * positionDeltaDir);
	SetPosition(oldPose.Position + positionDelta);

	vec<int, 2> windowSize = mSdl3Window->GetSizeInPixels();
	quat<double> orientationDelta = identity_quat<double>();

	if (mXrMouseMode == MouseMode::Cursor)
	{
		mXrMouseXY =
			mMouseDefault->Access(XrUi::Input::Components::Sdl3::Mouse::PointerPositionInWindowSpace)->GetValue();
	}
	else if (mXrMouseMode == MouseMode::Freelook)
	{
		auto dx = double(X(mXrMouseXYDelta)) / X(windowSize);
		auto dy = double(Y(mXrMouseXYDelta)) / Y(windowSize);

		const auto fov = mViewMono->GetFov();
		const double dYaw = -dx * (fov.Right - fov.Left) / si::radians;
		const double dPitch = -dy * (fov.Top - fov.Bottom) / si::radians;

		SetOrientation(roty_quat(dYaw) * oldPose.Orientation * rotx_quat(dPitch));
		orientationDelta = inverse(oldPose.Orientation) * roty_quat(dYaw) * oldPose.Orientation * rotx_quat(dPitch);
	}

	mXrMouseXYDelta = zero_vec<double, 2>();

	// TODO: Have Mouse use Kros Input system.
	double twist = 0;
	if (mMouseDefault->Access(Aux::Input::Components::Mouse::BackButton / Aux::Input::Components::Generic::Click)->GetValue())
		twist += 1;
	if (mMouseDefault->Access(Aux::Input::Components::Mouse::ForwardButton / Aux::Input::Components::Generic::Click)->GetValue())
		twist -= 1;

	mXrCursor->SetOrientation(rotz_quat((timeDelta * mTopTwistSpeed * twist).value()) * mXrCursor->GetOrientation());

	const auto fov = mViewMono->GetFov();
	const auto dx = X(mXrMouseXY)/X(windowSize) - 0.5;
	const auto dy = Y(mXrMouseXY)/Y(windowSize) - 0.5;

	// TODO: Support asymeteric FOVs.
	const auto fovX = fov.Right - fov.Left;
	const auto fovY = fov.Top - fov.Bottom;

	const auto cursorPlaneWidth = 2*tan(fovX/2)*mXrMouseZ;
	const auto cursorPlaneHeight = 2*tan(fovY/2)*mXrMouseZ;
	const vec<quantity<si::length>, 3> cursorPosition = {dx * cursorPlaneWidth, -dy * cursorPlaneHeight, -mXrMouseZ};
	
	mXrCursor->SetPosition(cursorPosition);

	auto cursorPose = mXrCursor->GetPose();

	const Kros::Utils::Geometry::Ray ray(cursorPose.Position, cursorPose.Orientation * vec<double, 3> { 0, 0, -1 });

	mXrGesturePointing->SetRay(ray);
	
	if (mXrGestureTouch)
		mXrGestureTouch->SetSphere(Sphere(cursorPose.Position, cTouchRadius));

	if (mXrGesturePush)
	{
		vec<double, 3> delta =
			(cursorPose.Position - mXrGesturePush->GetPoseRelativeTo(GetSpace()).value().Position) / si::meters +
			vec<double, 3>{ 0, 0, -2 };
		normalize(delta);

		mXrGesturePush->SetPose(cursorPose);
		mXrGesturePush->SetDirection(delta);
	}

	// HACK: This is a hack. Use events instead.
	if (auto root = GetRoot())
	{
		root->InjectGesture(mXrGesturePointing);

		if (mXrGestureTouch)
			root->InjectGesture(mXrGestureTouch);

		if (mXrGestureGrabPrimary)
			root->InjectGesture(mXrGestureGrabPrimary);

		if (mXrGestureGrabSecondary)
			root->InjectGesture(mXrGestureGrabSecondary);

		if (mXrGesturePush)
			root->InjectGesture(mXrGesturePush);

		if (mHandGestures)
			mHandGestures->InjectInto(root);
	}
}

void DesktopViewer::HandleWindowResized()
{
	const auto size = mSdl3Window->GetSizeInPixels();
	const auto width = X(size);
	const auto height = Y(size);

	const double aspectRatio = double(width)/double(height);
	const quantity<si::plane_angle> fovY(45 * degree::degrees);

	// https://en.wikipedia.org/wiki/Field_of_view_in_video_games
	mViewMono->SetFov(Fov(2 * atan(tan(fovY/2) * aspectRatio), fovY));
	mViewMono->SetRecommendedImageResolution(width, height);
}

void DesktopViewer::HandleWindowClosed()
{
	mWindowResizedConnection.disconnect();
	mWindowClosedConnection.disconnect();
	mKeyboardKeyClickChangedConnection.disconnect();
	mMouseScrollWheelVerticalSignaledConnection.disconnect();
	mMouseButtonClickChangedConnection.disconnect();
}

void DesktopViewer::HandleKeyPressed(Component<void> key)
{
	const bool ctrlModifier =
		mKeyboard->Access(Keyboard::LeftControl / Generic::Click)->GetValue() or
		mKeyboard->Access(Keyboard::RightControl / Generic::Click)->GetValue();

	if (key == Keyboard::Escape)
	{
		if (!GetHasFullspaceVrActivity())
			XrUiSession::GetInstance().InvokeStop();
		else
			SetIsVrActivityWindowStubPresented(!GetIsVrActivityWindowStubPresented());
	}
	else if (key == Keyboard::NumDot)
		SetMouseMode(MouseMode::Freelook);
	else if (key == Keyboard::NumPlus)
		SetOrientation(identity_quat<double>());
	else if (key == Keyboard::P)
	{
		if (ctrlModifier)
		{
			/*
			if (mXrDummy)
			{
				if (mXrDummy->GetParent())
					GetRoot()->RemoveChild(mXrDummy);
				else
				{
					GetRoot()->AddChildUnowned(mXrDummy);
					mXrDummy->SetPose
					(
						vec<double, 3>
						(
							XYZ
							(
								GetSelfToWorldTransformationMatrix() *
								vec<double, 4>
								{
									0,
									-(
										Human::Height::cMean -
										Human::Head::Length::cRoughAvg -
										2*cm
									)/2 / si::meters,
									Human::Head::Length::cRoughAvg / si::meters,
									1
								}
							)
						) * si::meters,
						GetAbsoluteOrientation()
					);
				}
			}
			*/
		}
	}
	else if (key == Keyboard::T)
	{
		if (ctrlModifier)
		{
			if (mXrGestureTouch)
				mXrGestureTouch = nullptr;
			else
			{
				mXrGestureTouch =
					make_shared<Gestures::AbsoluteTouch>(this, GetSpace());
			}
		}
	}
}

void DesktopViewer::HandleKeyReleased(Component<void> key)
{
	if (key == Keyboard::NumDot)
		SetMouseMode(MouseMode::Cursor);
}

void DesktopViewer::HandleMouseCursorMoved(vec<double, 2> cursor)
{
	mXrMouseXYDelta += cursor;
}

void DesktopViewer::HandleMouseScrollVertical(double scrollVertical)
{
	const auto scrollSpeedPerUnit = 0.5*cm;

	const auto mouseZ = scrollVertical;

	if (mouseZ != 0)
		mXrMouseZ = clamp(mXrMouseZ + mouseZ * scrollSpeedPerUnit, 0.0*m, Reference::Human::ThumbTipReach::cMale95p);
}

void DesktopViewer::HandleMouseButtonPressed(Component<void> mouseButton)
{
	if (mouseButton == Mouse::PrimaryButton)
	{
		mXrGestureGrabPrimary =
			make_shared<AbsoluteGrab>
			(
				this,
				mXrCursor->GetSpace(), 0*m
			);
	}
	else if (mouseButton == Mouse::SecondaryButton)
	{
		if (mXrGestureGrabSecondary)
		{
			mXrGestureGrabSecondary->Unmake();
			GetRoot()->RemoveChild(mXrCursorSecondaryGrab);
			mXrGestureGrabSecondary = nullptr;
		}
		else
		{
			GetRoot()->AddChildUnowned(mXrCursorSecondaryGrab);
			mXrCursorSecondaryGrab->SetPose(mXrCursor->GetAbsolutePose());
			mXrGestureGrabSecondary =
				make_shared<AbsoluteGrab>
				(
					this,
					mXrCursorSecondaryGrab->GetSpace(), 0*m
				);
		}
	}
	else if (mouseButton == Mouse::TertiaryButton)
	{
		if (mXrGesturePush)
		{
			mXrCursor->SetMode(Cursor::Mode::Normal);
			mXrGesturePush->Unmake();
			mXrGesturePush = nullptr;
		}
		else
		{
			mXrCursor->SetMode(Cursor::Mode::Push);

			mXrGesturePush =
				make_shared<AbsolutePush>
				(
					this,
					GetSpace(),
					Box(mXrCursor->GetPose(), { 1*cm, 1*cm, 1*cm }),
					vec<double, 3>{ 0, 0, -1 }
				);
		}
	}
}

void DesktopViewer::HandleMouseButtonReleased(Component<void> mouseButton)
{
	if (mouseButton == Mouse::PrimaryButton)
	{
		if (mXrGestureGrabPrimary)
		{
			mXrGestureGrabPrimary->Unmake();
			mXrGestureGrabPrimary = nullptr;
		}
	}
}
