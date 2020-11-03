#define BOOST_BIND_NO_PLACEHOLDERS

#include "DesktopViewer.hpp"

#include <boost/algorithm/clamp.hpp>
#include <boost/qvm/vec_mat_operations.hpp>
#include <boost/units/systems/si/time.hpp>

#include <OgreCamera.h>
#include <OgreRenderWindow.h>
#include <OgreRoot.h>
#include <OgreSceneNode.h>
#include <OgreViewport.h>

#include <Unicorn/Utils/Math/Constants.hpp>

#include <Unicorn/Aux/Geolocation/Measurers/FixedMeasurer.hpp>
#include <Unicorn/Aux/Input/Components/Generic.hpp>
#include <Unicorn/Aux/Input/Components/Keyboard.hpp>

#include <Unicorn/Xr/Root.hpp>
#include <Unicorn/Xr/XrUiSession.hpp>

#include <Unicorn/Xr/Geolocation/EarthView.hpp>
#include <Unicorn/Xr/Geolocation/TrackedEntityMeasurer.hpp>

#include <Unicorn/Xr/Gestures/Pointing.hpp>
#include <Unicorn/Xr/Gestures/Touch.hpp>
#include <Unicorn/Xr/Gestures/Grab.hpp>
#include <Unicorn/Xr/Gestures/Push.hpp>

#include <Unicorn/Xr/Input/Components/Ois.hpp>
#include <Unicorn/Xr/Input/SkeletonOverlays/SkeletonOverlay.hpp>

#include <Unicorn/Xr/Reference/HumanScale.hpp>
#include <Unicorn/Xr/Reference/HumanDummy.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include <Unicorn/Xr/Widgets/TextCaret.hpp>

#include "Unicorn/Sdk/Simulator/Cursor.hpp"
#include "Unicorn/Sdk/Simulator/Mockups/Orbiting/Orbit.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/ArCamera.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/detail/HandGestureController.hpp"

// TODO: Move to Unicorn::Xr::Compositor.
#include <OgreTechnique.h>
#include <OgreTextureManager.h>
#include <OgreMaterialManager.h>
#include <Unicorn/Xr/detail/OgreMediaConvert.hpp>
using namespace Unicorn::Xr::detail;

using namespace std;
using namespace std::placeholders;

using namespace boost::algorithm;
using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Geometry;
using namespace Unicorn::Utils::Math;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Clipboards;
using namespace Unicorn::Aux::Geolocation;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Aux::Input::Components;
using namespace Unicorn::Aux::Media;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geolocation;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Input::Components;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Input::SkeletonOverlays;
using namespace Unicorn::Xr::Layers;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Controllers;
using namespace Unicorn::Sdk::Simulator::Mockups;
using namespace Unicorn::Sdk::Simulator::Mockups::Orbiting;
using namespace Unicorn::Sdk::Simulator::Viewers;
using namespace Unicorn::Sdk::Simulator::Viewers::detail;

namespace
{
	constexpr auto cTouchRadius = 0.0*cm;
}

DesktopViewer::DesktopViewer
(
	Ogre::RenderWindow *window,
	OIS::InputManager* inputManager,
	Earth *earth,
	optional<RlCameraSet> &&rlCameraSet,
	const optional<Controllers::RemoteSkeletonAuthority> &remoteSkeletonAuthority
) :
	SimulatorViewer("Desktop Simulator Viewer", earth, move(rlCameraSet)),
	// TODO: Remove all old-style mArCamera* stuff.
	//mArCameraSet(arCameraSet ? AddChildUnowned(move(arCameraSet)) : nullptr),
	mWindow(window),
	mInputManager(inputManager),
	mXrCursor(AddChildUnowned(make_unique<Cursor>())),
	mXrCursorSecondaryGrab(make_unique<Cursor>()),
	mXrDummy(make_unique<Reference::HumanDummy>()),
	mXrGesturePointing
	(
		make_shared<Gestures::AbsolutePointing>(this, GetSpace())
	),
	mXrGestureTouch
	(
		make_shared<Gestures::AbsoluteTouch>(this, GetSpace())
	),
	mXrMouseMode(MouseMode::Cursor),
	mXrMouseZ(Reference::Human::ThumbTipReach::cFemale5p),
	mTopSpeed(0.5 * si::meters_per_second),
	//mTopSpeed(10 * si::meters_per_second),
	mTopTwistSpeed(tau * si::radians_per_second),
	mStationOrbitAnchor(nullptr),
	mStationOrbit(nullptr),
	mStation(make_unique<Station>(this))
{
	mWindow->setAutoUpdated(false);
	mWindow->removeAllViewports();

	mKeyboard->AddKeyClickChangedHandler
	(
		[this](const auto key, const auto oldValue, const auto newValue)
		{
			if (newValue)
				keyPressed(key);
			else
				keyReleased(key);
		}
	);

	mKeyboard->AddKeyRepeatedHandler(bind(&DesktopViewer::keyRepeated, this, _1));

	mMouse = static_cast<OIS::Mouse*>(mInputManager->createInputObject(OIS::OISMouse, true));
	mMouse->setGrab(false);
	mMouse->setHide(false);
	mMouse->capture();
	mMouse->setEventCallback(this);

	mViewMono = AddView(Video::StereoChannel::Center, GetSpace());
	mCompositor.SetViewRenderTarget(mViewMono.get(), mWindow);

	// Lock Ogre.
	const auto sceneNode = GetSceneNode();

	OgreBites::WindowEventUtilities::addWindowEventListener(mWindow, this);
	windowResized(mWindow);

	Ogre::Root::getSingleton().addFrameListener(this);

	if (remoteSkeletonAuthority)
		mSkeletonController = CreateSkeletonController(*remoteSkeletonAuthority);

	if (mSkeletonController)
	{
		mSkeletonController->SetOrigin(GetSpace().OffsetBy(Pose(0.0*m, 0.0*m, -0.5*Human::ThumbTipReach::cRoughAvg)));
		AddChild(make_unique<SkeletonOverlay>(&mSkeletonController->GetSkeleton()));
		mHandGestures = make_unique<HandGestureController>(this, &mSkeletonController->GetSkeleton());
	}
}

DesktopViewer::~DesktopViewer()
{
	if (mWindow)
	{
		windowClosed(mWindow);
		mWindow->destroy();
	}
}

void DesktopViewer::Update()
{
	UpdateRlTracking();

	if (mArCameraSet)
		mArCameraSet->PrepareForRendering(Video::StereoChannel::Center);

	if (mSkeletonController)
		mSkeletonController->Update();

	mCompositor.Render(Render());
	mWindow->update(true);
}

DesktopViewer::Frequency DesktopViewer::GetArPossibleFramerate()
{
	if (mArCameraSet)
		return mArCameraSet->GetPossibleFramerate();
	else
		return Frequency::from_value(0);
}

DesktopViewer::Frequency DesktopViewer::GetArActualFramerate()
{
	if (mArCameraSet)
		return mArCameraSet->GetActualFramerate();
	else
		return Frequency::from_value(0);
}

DesktopViewer::Duration DesktopViewer::GetArLatency()
{
	if (mArCameraSet)
		return mArCameraSet->GetLatency();
	else
		return Duration::from_value(numeric_limits<double>::infinity());
}

const Skeleton *DesktopViewer::GetSkeleton() const
{
	if (mSkeletonController)
		return &mSkeletonController->GetSkeleton();
	else
		return nullptr;
}

Station *DesktopViewer::GetStation()
{
	return mStation.get();
}

Orbit *DesktopViewer::GetStationOrbit()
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
			mMouse->setGrab(true);
			mMouse->setHide(true);
			break;
		case MouseMode::Cursor:
			mMouse->setMousePosition(X(mXrMouseXYi), Y(mXrMouseXYi));
			mMouse->setGrab(false);
			mMouse->setHide(false);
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

bool DesktopViewer::frameStarted(const Ogre::FrameEvent& evt)
{
	const auto timeDelta = evt.timeSinceLastFrame * si::seconds;

	mMouse->capture();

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

	auto &&mouseState = mMouse->getMouseState();
	quat<double> orientationDelta = identity_quat<double>();

	if (mXrMouseMode == MouseMode::Cursor)
	{
		X(mXrMouseXYi) = mouseState.X.abs;
		Y(mXrMouseXYi) = mouseState.Y.abs;
	}
	else if (mXrMouseMode == MouseMode::Freelook)
	{
		auto dx = double(mouseState.X.rel) / mouseState.width;
		auto dy = double(mouseState.Y.rel) / mouseState.height;

		//auto fovY = mCameraMono->getFOVy();
		//double dYaw = -(fovY * mCameraMono->getAspectRatio() * dx).valueRadians();
		//double dPitch = -(fovY * dy).valueRadians();

		const auto fov = mViewMono->GetFov();
		const double dYaw = -dx * (fov.Right - fov.Left) / si::radians;
		const double dPitch = -dy * (fov.Top - fov.Bottom) / si::radians;

		SetOrientation(roty_quat(dYaw) * oldPose.Orientation * rotx_quat(dPitch));
		orientationDelta = inverse(oldPose.Orientation) * roty_quat(dYaw) * oldPose.Orientation * rotx_quat(dPitch);
	}

	// TODO: Have Mouse use Unicorn Input system.
	double twist = 0;
	if (mouseState.buttonDown(OIS::MouseButtonID::MB_Button3))
		twist += 1;
	if (mouseState.buttonDown(OIS::MouseButtonID::MB_Button4))
		twist -= 1;

	mXrCursor->SetOrientation(rotz_quat((timeDelta * mTopTwistSpeed * twist).value()) * mXrCursor->GetOrientation());

	//Ogre::Ray oRay = mCameraMono->getCameraToViewportRay(double(X(mXrMouseXYi))  / mouseState.width, double(Y(mXrMouseXYi))  / mouseState.height);
	//ray.Start = vec<double, 3>{ oRay.getOrigin().x, oRay.getOrigin().y, oRay.getOrigin().z } * si::meters + positionDelta;
	//ray.Direction = vec<double, 3>{ oRay.getDirection().x, oRay.getDirection().y, oRay.getDirection().z };
	//ray = orientationDelta*(this->GetWorldToSelfTransformationMatrix() * ray);

	const auto fov = mViewMono->GetFov();
	const auto dx = double(X(mXrMouseXYi))/mouseState.width - 0.5;
	const auto dy = double(Y(mXrMouseXYi))/mouseState.height - 0.5;

	// TODO: Support asymeteric FOVs.
	const auto fovX = fov.Right - fov.Left;
	const auto fovY = fov.Top - fov.Bottom;

	const auto cursorPlaneWidth = 2*tan(fovX/2)*mXrMouseZ;
	const auto cursorPlaneHeight = 2*tan(fovY/2)*mXrMouseZ;
	const vec<quantity<si::length>, 3> cursorPosition = {dx * cursorPlaneWidth, -dy * cursorPlaneHeight, -mXrMouseZ};
	
	mXrCursor->SetPosition(cursorPosition);

	auto cursorPose = mXrCursor->GetPose();

	const Unicorn::Utils::Geometry::Ray ray(cursorPose.Position, cursorPose.Orientation * vec<double, 3> { 0, 0, -1 });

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

	if (mArCameraSet)
		mArCameraSet->Update();

	return true;
}

bool DesktopViewer::frameRenderingQueued(const Ogre::FrameEvent& evt)
{
	if (mWindow->isClosed())
		return false;

	return true;
}

void DesktopViewer::windowResized(Ogre::RenderWindow* rw)
{
	unsigned int width, height, depth;
	int left, top;
	rw->getMetrics(width, height, depth, left, top);

	const double aspectRatio = double(width)/double(height);
	const quantity<si::plane_angle> fovY(45 * degree::degrees);

	// https://en.wikipedia.org/wiki/Field_of_view_in_video_games
	mViewMono->SetFov(Fov(2 * atan(tan(fovY/2) * aspectRatio), fovY));
	mViewMono->SetRecommendedImageResolution(width, height);

	const OIS::MouseState &ms = mMouse->getMouseState();
	ms.width = width;
	ms.height = height;
}

void DesktopViewer::windowClosed(Ogre::RenderWindow* rw)
{
	if (rw == mWindow)
	{
		OgreBites::WindowEventUtilities::removeWindowEventListener(mWindow, this);

		if (mInputManager)
		{
			mInputManager->destroyInputObject(mMouse);
			mKeyboard = nullptr;

			OIS::InputManager::destroyInputSystem(mInputManager);
			mInputManager = nullptr;
		}
	}
}

bool DesktopViewer::keyPressed(Component<void> key)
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
			if (mXrDummy->GetParent())
				mXrDummy->SetParent(nullptr);
			else
			{
				mXrDummy->SetParent(GetRoot());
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

	return true;
}

bool DesktopViewer::keyReleased(Component<void> key)
{
	if (key == Keyboard::NumDot)
		SetMouseMode(MouseMode::Cursor);

	return true;
}

bool DesktopViewer::keyRepeated(Component<void> key)
{
	return true;
}

bool DesktopViewer::mouseMoved(const OIS::MouseEvent &arg)
{
	const auto scrollUnit = 120;
	const auto scrollSpeedPerUnit = 0.5*cm;

	auto &&mouseZ = arg.state.Z.rel;

	if (mouseZ != 0)
		mXrMouseZ = clamp(mXrMouseZ + mouseZ * scrollSpeedPerUnit/scrollUnit, 0.0*m, Reference::Human::ThumbTipReach::cMale95p);

	return true;
}

bool DesktopViewer::mousePressed(const OIS::MouseEvent &arg, OIS::MouseButtonID id)
{
	switch (id)
	{
		case OIS::MB_Left:
			mXrGestureGrabPrimary =
				make_shared<AbsoluteGrab>
				(
					this,
					mXrCursor->GetSpace(), 0*m
				);
			break;
		case OIS::MB_Right:
			if (mXrGestureGrabSecondary)
			{
				mXrCursorSecondaryGrab->SetParent(nullptr);
				mXrGestureGrabSecondary->Unmake();
				mXrGestureGrabSecondary = nullptr;
			}
			else
			{
				mXrCursorSecondaryGrab->SetParent(GetRoot());
				mXrCursorSecondaryGrab->SetPose(mXrCursor->GetAbsolutePose());
				mXrGestureGrabSecondary =
					make_shared<AbsoluteGrab>
					(
						this,
						mXrCursorSecondaryGrab->GetSpace(), 0*m
					);
			}
			break;
		case OIS::MB_Middle:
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
			break;
		default:
			break;
	}

	return true;
}

bool DesktopViewer::mouseReleased(const OIS::MouseEvent &arg, OIS::MouseButtonID id)
{
	if (id == OIS::MB_Left)
	{
		if (mXrGestureGrabPrimary)
		{
			mXrGestureGrabPrimary->Unmake();
			mXrGestureGrabPrimary = nullptr;
		}
	}

	return true;
}
