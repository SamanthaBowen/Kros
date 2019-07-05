#include "DesktopViewer.hpp"

#include <boost/algorithm/clamp.hpp>
#include <boost/qvm/vec_mat_operations.hpp>
#include <boost/units/systems/si/time.hpp>

#include <OgreCamera.h>
#include <OgreRenderWindow.h>
#include <OgreRoot.h>
#include <OgreSceneNode.h>
#include <OgreViewport.h>

#include <Unicorn/Aux/Geolocation/Measurers/FixedMeasurer.hpp>

#include <Unicorn/Xr/Root.hpp>
#include <Unicorn/Xr/XrSession.hpp>

#include <Unicorn/Xr/Geolocation/EarthView.hpp>
#include <Unicorn/Xr/Geolocation/TrackedEntityMeasurer.hpp>

#include <Unicorn/Xr/Gestures/Pointing.hpp>
#include <Unicorn/Xr/Gestures/Touch.hpp>
#include <Unicorn/Xr/Gestures/Grab.hpp>
#include <Unicorn/Xr/Gestures/Push.hpp>

#include <Unicorn/Xr/Input/SkeletonOverlays/SkeletonOverlay.hpp>

#include <Unicorn/Xr/Reference/HumanScale.hpp>
#include <Unicorn/Xr/Reference/HumanDummy.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

#include <Unicorn/Xr/Widgets/TextCaret.hpp>

#include "Unicorn/Sdk/Simulator/Cursor.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/ArCamera.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/detail/HandGestureController.hpp"

using namespace std;

using namespace boost::algorithm;
using namespace boost::qvm;
using namespace boost::units;

using namespace OIS;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Clipboards;
using namespace Unicorn::Aux::Geolocation;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geolocation;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Input::Skeletons;
using namespace Unicorn::Xr::Input::SkeletonOverlays;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator;
using namespace Unicorn::Sdk::Simulator::Controllers;
using namespace Unicorn::Sdk::Simulator::Viewers;
using namespace Unicorn::Sdk::Simulator::Viewers::detail;

namespace
{
	constexpr auto cTouchRadius = 0.0*m;
}

DesktopViewer::DesktopViewer
(
	Ogre::RenderWindow *window,
	OIS::InputManager* inputManager,
	Earth *earth,
	unique_ptr<ArCameraSet> arCameraSet
) :
	SimulatorViewer("Desktop Simulator Viewer", earth),
	mArCameraSet(arCameraSet ? AddChildUnowned(move(arCameraSet)) : nullptr),
	mWindow(window),
	mCameraMono(nullptr),
	mInputManager(inputManager),
	mXrCursor(AddChildUnowned(make_unique<Cursor>())),
	mXrCursorSecondaryGrab(make_unique<Cursor>()),
	mXrDummy(make_unique<Reference::HumanDummy>()),
	mXrGesturePointing
	(
		make_shared<Gestures::AbsolutePointing>(this)
	),
	mXrGestureTouch
	(
		make_shared<Gestures::AbsoluteTouch>(this)
	),
	mXrMouseMode(MouseMode::Cursor),
	mXrMouseZ(Reference::Human::ThumbTipReach::cFemale5p),
	mTopSpeed(0.5 * si::meters_per_second)
	//mTopSpeed(10 * si::meters_per_second)
{
	mKeyboard = static_cast<OIS::Keyboard*>(mInputManager->createInputObject(OIS::OISKeyboard, true));
	mKeyboard->setGrab(false);
	mKeyboard->capture();
	mKeyboard->setEventCallback(this);

	mMouse = static_cast<OIS::Mouse*>(mInputManager->createInputObject(OIS::OISMouse, true));
	mMouse->setGrab(false);
	mMouse->setHide(false);
	mMouse->capture();
	mMouse->setEventCallback(this);

	// Lock Ogre.
	const auto sceneNode = GetSceneNode();

	windowResized(mWindow);
	Ogre::WindowEventUtilities::addWindowEventListener(mWindow, this);

	Ogre::Root::getSingleton().addFrameListener(this);

	InitializeOgre();

	//mSkeletonController = make_unique<LeapMotionV2>();

	string remoteServerAddress;
	string remotePassphrase;

	cout << "Remote Skeleton Server Address (or \"none\" to disable Remote Skeleton): " << flush;
	cin >> remoteServerAddress;

	if (remoteServerAddress != "none")
	{
		cout << "Remote Skeleton Passphrase: " << flush;
		cin >> remotePassphrase;

		mSkeletonController = make_unique<RemoteSkeletonController>(remoteServerAddress, remotePassphrase);
	}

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

void DesktopViewer::InitializeOgre()
{
	auto sceneNode = GetSceneNode();

	mCameraMono = sceneNode->getCreator()->createCamera("Camera");
	mCameraMono->setNearClipDistance(0.001);

	auto cameraNode = sceneNode->createChildSceneNode();
	cameraNode->lookAt(Ogre::Vector3(0, 0, -256), Ogre::Node::TransformSpace::TS_PARENT);
	cameraNode->attachObject(mCameraMono);

	mWindow->removeAllViewports();
	mViewportMono = unique_ptr<Ogre::Viewport>(mWindow->addViewport(mCameraMono));
	mViewportMono->setBackgroundColour(Ogre::ColourValue::Black);

	mCameraMono->setAspectRatio
	(
		Ogre::Real(mViewportMono->getActualWidth()) / Ogre::Real(mViewportMono->getActualHeight())
	);
}

void DesktopViewer::Update()
{
	if (mArCameraSet)
		mArCameraSet->PrepareForRendering(StereoChannel::Mono);

	if (mSkeletonController)
		mSkeletonController->Update();

	mWindow->update(true);
}

double DesktopViewer::GetAverageFps()
{
	// Lock Ogre.
	const auto sceneNode = GetSceneNode();

	return mWindow->getStatistics().avgFPS;
}

double DesktopViewer::GetArPossibleFps()
{
	if (mArCameraSet)
		return mArCameraSet->GetPossibleFramerate()/si::hertz;
	else
		return 0.0;
}

double DesktopViewer::GetArActualFps()
{
	if (mArCameraSet)
		return mArCameraSet->GetActualFramerate()/si::hertz;
	else
		return 0.0;
}

DesktopViewer::Duration DesktopViewer::GetArLatency()
{
	if (mArCameraSet)
		return mArCameraSet->GetLatency();
	else
		return Duration::from_value(numeric_limits<double>::infinity());
}

shared_ptr<TextCaret> DesktopViewer::ConsiderCaret
(
	TextFeatureBase *target,
	const vec<Length, 3> &relativePosition
)
{
	if (mXrCaret)
	{
		mXrCaret->StopAttachedSelection();
		mXrCaret->RemoveSelf();
	}

	mXrCaret = make_shared<TextCaret>(this, target, relativePosition);

	if (mXrTextController)
		mXrTextController->SetCaret(mXrCaret);

	return mXrCaret;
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

bool DesktopViewer::frameStarted(const Ogre::FrameEvent& evt)
{
	const auto timeDelta = evt.timeSinceLastFrame * si::seconds;

	mKeyboard->capture();
	mMouse->capture();

	vec<double, 3> positionDeltaDir = { 0, 0, 0 };

	if (mKeyboard->isKeyDown(KC_NUMPAD4))
		X(positionDeltaDir) -= 1;
	if (mKeyboard->isKeyDown(KC_NUMPAD6))
		X(positionDeltaDir) += 1;
	if (mKeyboard->isKeyDown(KC_NUMPAD8))
		Z(positionDeltaDir) -= 1;
	if (mKeyboard->isKeyDown(KC_NUMPAD5) || mKeyboard->isKeyDown(KC_NUMPAD2))
		Z(positionDeltaDir) += 1;
	if (mKeyboard->isKeyDown(KC_NUMPAD1))
		Y(positionDeltaDir) -= 1;
	if (mKeyboard->isKeyDown(KC_NUMPAD9))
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
		auto fovY = mCameraMono->getFOVy();

		double dYaw = -(fovY * mCameraMono->getAspectRatio() * dx).valueRadians();
		double dPitch = -(fovY * dy).valueRadians();

		SetOrientation(roty_quat(dYaw) * oldPose.Orientation * rotx_quat(dPitch));
		orientationDelta = inverse(oldPose.Orientation) * roty_quat(dYaw) * oldPose.Orientation * rotx_quat(dPitch);
	}

	Ogre::Ray oRay = mCameraMono->getCameraToViewportRay(double(X(mXrMouseXYi))  / mouseState.width, double(Y(mXrMouseXYi))  / mouseState.height);

	Unicorn::Xr::Geometry::Ray ray;

	// HACK: Apply deltas to avoid cursor lagging behind.

	ray.Start = vec<double, 3>{ oRay.getOrigin().x, oRay.getOrigin().y, oRay.getOrigin().z } * si::meters + positionDelta;
	ray.Direction = vec<double, 3>{ oRay.getDirection().x, oRay.getDirection().y, oRay.getDirection().z };

	ray = orientationDelta*(this->GetWorldToSelfTransformationMatrix() * ray);

	auto cursorPosition = ray.Start + (normalized(ray.Direction) * mXrMouseZ);

	cursorPosition *= double(-mXrMouseZ/Z(cursorPosition));

	mXrCursor->SetPose(Pose(cursorPosition));

	auto cursorAbsPose = mXrCursor->GetAbsolutePose();

	ray.Start = cursorAbsPose.Position;
	ray.Direction = cursorAbsPose.Orientation * ray.Direction;

	mXrGesturePointing->SetRay(ray);

	if (mXrGestureTouch)
		mXrGestureTouch->SetSphere(Sphere(cursorAbsPose.Position, cTouchRadius));

	if (mXrGestureGrabPrimary)
	{
		mXrGestureGrabPrimary->SetPose(cursorAbsPose);
		mXrGestureGrabPrimary->SetRadius(0);
	}

	if (mXrGesturePush)
	{
		vec<double, 3> delta =
			(cursorAbsPose.Position - mXrGesturePush->GetPose().Position) / si::meters +
			GetAbsoluteOrientation() * vec<double, 3>{ 0, 0, -2 };
		normalize(delta);

		mXrGesturePush->SetPose(cursorAbsPose);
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

	const OIS::MouseState &ms = mMouse->getMouseState();
	ms.width = width;
	ms.height = height;
}

void DesktopViewer::windowClosed(Ogre::RenderWindow* rw)
{
	if (rw == mWindow)
	{
		Ogre::WindowEventUtilities::removeWindowEventListener(mWindow, this);

		if (mInputManager)
		{
			mInputManager->destroyInputObject(mMouse);
			mInputManager->destroyInputObject(mKeyboard);

			OIS::InputManager::destroyInputSystem(mInputManager);
			mInputManager = nullptr;
		}
	}
}

bool DesktopViewer::keyPressed(const KeyEvent &arg)
{
	switch (arg.key)
	{
		case KeyCode::KC_ESCAPE:
			XrSession::GetInstance().InvokeStop();
			break;
		case KeyCode::KC_DECIMAL:
			SetMouseMode(MouseMode::Freelook);
			break;
		case KeyCode::KC_ADD:
			SetOrientation(identity_quat<double>());
			break;
		case KeyCode::KC_C:
			if (mKeyboard->isModifierDown(Keyboard::Modifier::Ctrl))
			{
				if (mXrCaret)
				{
					if (auto selection = mXrCaret->GetAttachedSelection())
						mClipboard.MakeClip(selection->GetSelected());
				}
			}
			break;
		case KeyCode::KC_X:
			if (mKeyboard->isModifierDown(Keyboard::Modifier::Ctrl))
			{
				if (mXrCaret)
				{
					if (auto selection = mXrCaret->GetAttachedSelection())
					{
						mClipboard.MakeClip(selection->GetSelected());
						selection->DeleteSelected();
						mXrCaret->StopAttachedSelection();
					}
				}
			}
			break;
		case KeyCode::KC_P:
			if (mKeyboard->isModifierDown(Keyboard::Modifier::Ctrl))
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
			break;
		case KeyCode::KC_T:
			if (mKeyboard->isModifierDown(Keyboard::Modifier::Ctrl))
			{
				if (mXrGestureTouch)
					mXrGestureTouch = nullptr;
				else
				{
					mXrGestureTouch =
						make_shared<Gestures::AbsoluteTouch>(this);
				}
			}
			break;
		default:
			break;
	}

	HandleCaretActionKey(arg);

	return true;
}

bool DesktopViewer::keyReleased(const KeyEvent &arg)
{
	if (arg.key == KeyCode::KC_DECIMAL)
		SetMouseMode(MouseMode::Cursor);

	return true;
}

bool DesktopViewer::keyRepeated(const KeyEvent &arg)
{
	HandleCaretActionKey(arg);
	return true;
}

void DesktopViewer::HandleCaretActionKey(const OIS::KeyEvent &arg)
{
	if (mXrCaret)
	{
		switch (arg.key)
		{
			case KeyCode::KC_A:
				if (mKeyboard->isModifierDown(Keyboard::Modifier::Ctrl))
				{
					if (mXrCaret)
					{
						mXrCaret->StopAttachedSelection();
						mXrCaret->Move(ContentDirection::PreviousLine, Input::TextUnit::Document);
						mXrCaret->StartAttachedSelection();
						mXrCaret->Move(ContentDirection::NextLine, Input::TextUnit::Document);
					}
				}
				break;
			case KeyCode::KC_LEFT:
				HandleCaretSelectKey();
				mXrCaret->Move(ContentDirection::Left);
				break;
			case KeyCode::KC_RIGHT:
				HandleCaretSelectKey();
				mXrCaret->Move(ContentDirection::Right);
				break;
			case KeyCode::KC_UP:
				HandleCaretSelectKey();
				mXrCaret->Move(ContentDirection::Up);
				break;
			case KeyCode::KC_DOWN:
				HandleCaretSelectKey();
				mXrCaret->Move(ContentDirection::Down);
				break;
			case KeyCode::KC_HOME:
				HandleCaretSelectKey();
				if (mKeyboard->isModifierDown(Keyboard::Modifier::Ctrl))
					mXrCaret->Move(ContentDirection::PreviousLine, TextUnit::Document);
				else
					mXrCaret->Move(ContentDirection::Previous, TextUnit::Document);
				break;
			case KeyCode::KC_END:
				HandleCaretSelectKey();
				if (mKeyboard->isModifierDown(Keyboard::Modifier::Ctrl))
					mXrCaret->Move(ContentDirection::NextLine, TextUnit::Document);
				else
					mXrCaret->Move(ContentDirection::Next, TextUnit::Document);
				break;
			case KeyCode::KC_PGUP:
				HandleCaretSelectKey();
				mXrCaret->Move(ContentDirection::PreviousLine, TextUnit::Document);
				break;
			case KeyCode::KC_PGDOWN:
				HandleCaretSelectKey();
				mXrCaret->Move(ContentDirection::NextLine, TextUnit::Document);
				break;
			case KeyCode::KC_NUMPAD0:
			case KeyCode::KC_NUMPAD1:
			case KeyCode::KC_NUMPAD2:
			case KeyCode::KC_NUMPAD3:
			case KeyCode::KC_NUMPAD4:
			case KeyCode::KC_NUMPAD5:
			case KeyCode::KC_NUMPAD6:
			case KeyCode::KC_NUMPAD7:
			case KeyCode::KC_NUMPAD8:
			case KeyCode::KC_NUMPAD9:
			case KeyCode::KC_DECIMAL:
			case KeyCode::KC_ADD:
				return;
			case KeyCode::KC_V:
				if (mKeyboard->isModifierDown(Keyboard::Modifier::Ctrl))
				{
					if (auto clip = mClipboard.GetPrimaryClip())
					{
						if (auto value = clip->GetValue())
						{
							if (auto selection = mXrCaret->GetAttachedSelection())
							{
								selection->DeleteSelected();
								mXrCaret->StopAttachedSelection();
							}

							mXrCaret->Insert(*value);
						}
					}

					return;
				}
				break;
			default:
				break;
		}

		if (arg.text != 0 && !mKeyboard->isModifierDown(Keyboard::Modifier::Ctrl))
		{
			if
			(
				arg.text != '\x1B'					// Escape
			)
			{
				if (arg.text == '\b')				// Backspace
				{
					if (auto selection = mXrCaret->GetAttachedSelection())
					{
						selection->DeleteSelected();
						mXrCaret->StopAttachedSelection();
					}
					else
						mXrCaret->Delete(ContentDirection::Previous);
				}
				else if (arg.text == '\x7F')		// Delete
				{
					if (auto selection = mXrCaret->GetAttachedSelection())
					{
						selection->DeleteSelected();
						mXrCaret->StopAttachedSelection();
					}
					else
						mXrCaret->Delete(ContentDirection::Next);
				}
				else if (arg.text == '\r')			// Carrage Return
				{
					if (auto selection = mXrCaret->GetAttachedSelection())
					{
						selection->DeleteSelected();
						mXrCaret->StopAttachedSelection();
					}

					mXrCaret->Insert(u8"\n");
				}
				else								// Regular Text
				{
					if (auto selection = mXrCaret->GetAttachedSelection())
					{
						selection->DeleteSelected();
						mXrCaret->StopAttachedSelection();
					}

					mXrCaret->Insert(utf32({arg.text}));
				}
			}
		}
	}
}

void DesktopViewer::HandleCaretSelectKey()
{
	if (mKeyboard->isKeyDown(KeyCode::KC_LSHIFT))
		mXrCaret->StartAttachedSelection();
	else
		mXrCaret->StopAttachedSelection();
}

bool DesktopViewer::mouseMoved(const MouseEvent &arg)
{
	auto &&mouseZ = arg.state.Z.rel;

	if (mouseZ != 0)
		mXrMouseZ = clamp(mXrMouseZ + mouseZ * 1*cm/120, 0.0*m, Reference::Human::ThumbTipReach::cMale95p);

	return true;
}

bool DesktopViewer::mousePressed(const MouseEvent &arg, OIS::MouseButtonID id)
{
	switch (id)
	{
		case OIS::MB_Left:
			mXrGestureGrabPrimary =
				make_shared<AbsoluteGrab>
				(
					this,
					mXrCursor->GetAbsolutePose(), 0*m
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
						mXrCursorSecondaryGrab->GetAbsolutePose(), 0*m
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
						Box(mXrCursor->GetAbsolutePose(), { 1*cm, 1*cm, 1*cm }),
						GetAbsoluteOrientation() * vec<double, 3>{ 0, 0, -1 }
					);
			}
			break;
		default:
			break;
	}

	return true;
}

bool DesktopViewer::mouseReleased(const MouseEvent &arg, OIS::MouseButtonID id)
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
