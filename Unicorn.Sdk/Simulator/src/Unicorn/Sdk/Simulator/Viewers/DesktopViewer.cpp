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

#include <Unicorn/Aux/Geolocation/Measurers/FixedMeasurer.hpp>
#include <Unicorn/Aux/Input/Components/Generic.hpp>
#include <Unicorn/Aux/Input/Components/Keyboard.hpp>

#include <Unicorn/Xr/Root.hpp>
#include <Unicorn/Xr/XrSession.hpp>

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
#include "Unicorn/Sdk/Simulator/Viewers/ArCamera.hpp"
#include "Unicorn/Sdk/Simulator/Viewers/detail/HandGestureController.hpp"

using namespace std;
using namespace std::placeholders;

using namespace boost::algorithm;
using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Clipboards;
using namespace Unicorn::Aux::Geolocation;
using namespace Unicorn::Aux::Input;
using namespace Unicorn::Aux::Input::Components;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Flow;
using namespace Unicorn::Xr::Geolocation;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Input;
using namespace Unicorn::Xr::Input::Components;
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
	constexpr auto cTouchRadius = 0.0*cm;
}

DesktopViewer::DesktopViewer
(
	Ogre::RenderWindow *window,
	OIS::InputManager* inputManager,
	Earth *earth,
	unique_ptr<ArCameraSet> arCameraSet,
	const optional<Controllers::RemoteSkeletonAuthority> &remoteSkeletonAuthority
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
		make_shared<Gestures::AbsoluteTouch>(this, GetSpace())
	),
	mXrMouseMode(MouseMode::Cursor),
	mXrMouseZ(Reference::Human::ThumbTipReach::cFemale5p),
	mTopSpeed(0.5 * si::meters_per_second)
	//mTopSpeed(10 * si::meters_per_second)
{
	mKeyboard = make_unique<OisKeyboard>();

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

	// Lock Ogre.
	const auto sceneNode = GetSceneNode();

	windowResized(mWindow);
	Ogre::WindowEventUtilities::addWindowEventListener(mWindow, this);

	Ogre::Root::getSingleton().addFrameListener(this);

	InitializeOgre();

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
		// TODO: Should this be done in the caret's destructor instead?
		mXrCaret->StopAttachedSelection();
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

	mKeyboard->Update();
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

	auto cursorPose = mXrCursor->GetPose();
	auto cursorAbsPose = mXrCursor->GetAbsolutePose();

	ray.Start = cursorAbsPose.Position;
	ray.Direction = cursorAbsPose.Orientation * ray.Direction;

	mXrGesturePointing->SetRay(ray);
	
	if (mXrGestureTouch)
		mXrGestureTouch->SetSphere(Sphere(cursorPose.Position, cTouchRadius));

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
		XrSession::GetInstance().InvokeStop();
	}
	else if (key == Keyboard::NumDot)
	{
		SetMouseMode(MouseMode::Freelook);
	}
	else if (key == Keyboard::NumPlus)
	{
		SetOrientation(identity_quat<double>());
	}
	else if (key == Keyboard::C)
	{
		if (ctrlModifier)
		{
			if (mXrCaret)
			{
				if (auto selection = mXrCaret->GetAttachedSelection())
					mClipboard.MakeClip(selection->GetSelected());
			}
		}
	}
	else if (key == Keyboard::X)
	{
		if (ctrlModifier)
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
	}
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

	HandleCaretActionKey(key);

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
	HandleCaretActionKey(key);
	return true;
}

void DesktopViewer::HandleCaretActionKey(Component<void> key)
{
	const bool ctrlModifier =
		mKeyboard->Access(Keyboard::LeftControl / Generic::Click)->GetValue() or
		mKeyboard->Access(Keyboard::RightControl / Generic::Click)->GetValue();

	if (mXrCaret)
	{
		if (key == Keyboard::A)
		{
			if (ctrlModifier)
			{
				mXrCaret->StopAttachedSelection();
				mXrCaret->Move(ContentDirection::PreviousLine, Input::TextUnit::Document);
				mXrCaret->StartAttachedSelection();
				mXrCaret->Move(ContentDirection::NextLine, Input::TextUnit::Document);
			}
		}
		else if (key == Keyboard::ArrowLeft)
		{
			HandleCaretSelectKey();
			mXrCaret->Move(ContentDirection::Left);
		}
		else if (key == Keyboard::ArrowRight)
		{
			HandleCaretSelectKey();
			mXrCaret->Move(ContentDirection::Right);
		}
		else if (key == Keyboard::ArrowUp)
		{
			HandleCaretSelectKey();
			mXrCaret->Move(ContentDirection::Up);
		}
		else if (key == Keyboard::ArrowDown)
		{
			HandleCaretSelectKey();
			mXrCaret->Move(ContentDirection::Down);
		}
		else if (key == Keyboard::Home)
		{
			HandleCaretSelectKey();
			if (ctrlModifier)
				mXrCaret->Move(ContentDirection::PreviousLine, TextUnit::Document);
			else
				mXrCaret->Move(ContentDirection::Previous, TextUnit::Document);
		}
		else if (key == Keyboard::End)
		{
			HandleCaretSelectKey();
			if (ctrlModifier)
				mXrCaret->Move(ContentDirection::NextLine, TextUnit::Document);
			else
				mXrCaret->Move(ContentDirection::Next, TextUnit::Document);
		}
		else if (key == Keyboard::PageUp)
		{
			HandleCaretSelectKey();
			mXrCaret->Move(ContentDirection::PreviousLine, TextUnit::Document);
		}
		else if (key == Keyboard::PageDown)
		{
			HandleCaretSelectKey();
			mXrCaret->Move(ContentDirection::NextLine, TextUnit::Document);
		}
		else if
		(
			key == Keyboard::Num0 or
			key == Keyboard::Num1 or
			key == Keyboard::Num2 or
			key == Keyboard::Num3 or
			key == Keyboard::Num4 or
			key == Keyboard::Num5 or
			key == Keyboard::Num6 or
			key == Keyboard::Num7 or
			key == Keyboard::Num8 or
			key == Keyboard::Num9 or
			key == Keyboard::NumDot or
			key == Keyboard::NumPlus
		)
			return;
		else if (key == Keyboard::V)
		{
			if (ctrlModifier)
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
		}

		const char32_t text = mKeyboard->Access(key / Ois::Keyboard::Text)->GetValue();

		if (text != 0 and !ctrlModifier)
		{
			if
			(
				text != '\x1B'					// Escape
			)
			{
				if (text == '\b')				// Backspace
				{
					if (auto selection = mXrCaret->GetAttachedSelection())
					{
						selection->DeleteSelected();
						mXrCaret->StopAttachedSelection();
					}
					else
						mXrCaret->Delete(ContentDirection::Previous);
				}
				else if (text == '\x7F')		// Delete
				{
					if (auto selection = mXrCaret->GetAttachedSelection())
					{
						selection->DeleteSelected();
						mXrCaret->StopAttachedSelection();
					}
					else
						mXrCaret->Delete(ContentDirection::Next);
				}
				else if (text == '\r')			// Carrage Return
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

					mXrCaret->Insert(utf32({text}));
				}
			}
		}
	}
}

void DesktopViewer::HandleCaretSelectKey()
{
	const bool leftShift =
		mKeyboard->Access(Keyboard::LeftShift / Generic::Click)->GetValue();

	if (leftShift)
		mXrCaret->StartAttachedSelection();
	else
		mXrCaret->StopAttachedSelection();
}

bool DesktopViewer::mouseMoved(const OIS::MouseEvent &arg)
{
	auto &&mouseZ = arg.state.Z.rel;

	if (mouseZ != 0)
		mXrMouseZ = clamp(mXrMouseZ + mouseZ * 1*cm/120, 0.0*m, Reference::Human::ThumbTipReach::cMale95p);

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
