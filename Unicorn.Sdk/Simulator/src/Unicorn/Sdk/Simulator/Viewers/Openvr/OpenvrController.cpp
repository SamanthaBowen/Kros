#include "OpenvrController.hpp"

#include <optional>
#include <boost/uuid/nil_generator.hpp>

#include <openvr.h>

#include <OgreEntity.h>
#include <OgreSceneManager.h>
#include <OgreSceneNode.h>

#include <Unicorn/Aux/Input/Components/Generic.hpp>

#include <Unicorn/Xr/Root.hpp>
#include <Unicorn/Xr/detail/Parts/Cube.hpp>
#include <Unicorn/Xr/Gestures/Pointing.hpp>
#include <Unicorn/Xr/Gestures/Touch.hpp>
#include <Unicorn/Xr/Gestures/Push.hpp>
#include <Unicorn/Xr/Gestures/Grab.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>
#include <Unicorn/Xr/Sources/StorageSource.hpp>
#include <Unicorn/Xr/Widgets/RulerEnd.hpp>

#include "../OpenvrViewer.hpp"
#include "OpenvrRenderModel.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;
using namespace boost::uuids;

using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Aux::Input;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Reference;
using namespace Unicorn::Xr::Sources;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Features;

using namespace Unicorn::Sdk::Simulator::Viewers;
using namespace Unicorn::Sdk::Simulator::Viewers::Openvr;

template <typename... Ts>
OpenvrController::ComponentValues::ComponentValues(const Path<Ts> &... components)
{
	FillSources(components...);
}

void OpenvrController::ComponentValues::FillSources()
{
}

template <typename T0, typename... TRemaining>
void OpenvrController::ComponentValues::FillSources
(const Path<T0> &c0, const Path<TRemaining> &... cr)
{
	mSources.emplace(c0, make_shared<StorageSource<T0>>());
	FillSources(cr...);
}

template <typename T>
shared_ptr<Source<T>> OpenvrController::ComponentValues::GetSource(const Path<T> &component)
{
	return
		static_pointer_cast<Source<T>>(mSources.at(component));
}

namespace
{
	Path<bool> gMenuClickPath = Components::Generic::Menu / Components::Generic::Click;
	Path<optional<vec<double, 2>>> gTouchpadTouchTrackPath = Components::Generic::Trackpad / Components::Generic::TouchTrack;
	Path<bool> gTouchpadClickPath = Components::Generic::Trackpad / Components::Generic::Click;
	Path<double> gTriggerPressPath = Components::Generic::Trigger / Components::Generic::Press;
	Path<bool> gGripClickPath = Components::Generic::Grip / Components::Generic::Click;

	const Path<bool> &GetButtonClickPath(vr::EVRButtonId button)
	{
		switch (button)
		{
			case vr::k_EButton_ApplicationMenu:
				return gMenuClickPath;
			case vr::k_EButton_Grip:
				return gGripClickPath;
			case vr::k_EButton_System:
			case vr::k_EButton_DPad_Left:
			case vr::k_EButton_DPad_Up:
			case vr::k_EButton_DPad_Right:
			case vr::k_EButton_DPad_Down:
			case vr::k_EButton_A:
			default:
				throw logic_error("Internal Unicorn Error: No corresponding Component for Openvr button.");
		}
	}
}

OpenvrController::OpenvrController(OpenvrViewer *viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Controller", viewer, index),
	mComponentValues
	(
		new ComponentValues
		(
			gMenuClickPath,
			gTouchpadTouchTrackPath,
			gTouchpadClickPath,
			gTriggerPressPath,
			gGripClickPath
		)
	),
	mCube(AddChildUnowned(make_unique<Cube>(Xr::detail::Material::Danger, vec<Length, 3>{ 1*cm, 1*cm, 1*cm }))),
	mDebugLabel(AddChildUnowned(make_unique<Label>("Debug Label", ""))),
	mStatusLabel(nullptr),
	mRulerEnd0(nullptr),
	mRulerEnd1(nullptr),
	mXrGesturePointing
	(
		make_shared<Gestures::AbsolutePointing>(viewer)
	),
	mXrGestureTouch
	(
		make_shared<Gestures::AbsoluteTouch>(viewer)
	),
	mXrGesturePush
	(
		make_shared<Gestures::AbsolutePush>(viewer)
	)
{
	// Add grip handler.
	mComponentValues->GetSource(gGripClickPath)->AddValueChangedHandler
	(
		[this](auto o, auto n)
		{
			if (!*o && *n)
			{
				// Begin Grab
				if (mViewer)
				{
					mXrGestureGrab = make_shared<AbsoluteGrab>
					(
						mViewer,
						GetAbsolutePose(), 0*m
					);
				}
			}
			else if (*o && !*n)
			{
				// End Grab
				if (mXrGestureGrab)
				{
					mXrGestureGrab->Unmake();
					mXrGestureGrab = nullptr;
				}
			}
		}
	);

	// Add trigger handler.
	mComponentValues->GetSource(gTriggerPressPath)->AddValueChangedHandler
	(
		[this](auto o, auto n)
		{
			if ((*o < 1.0) && (*n >= 1.0))
			{
				if (mRulerEdge)
					mRulerEdge->SetParent(nullptr);
				if (mRulerEnd0)
					mRulerEnd0->SetParent(nullptr);
				if (mRulerEnd1)
					mRulerEnd1->SetParent(nullptr);

				auto ruler = RulerEdge::CreateRuler();
				mRulerEdge = move(ruler);
				GetRoot()->AddChildUnowned(mRulerEdge);

				const auto rulerEnds = ruler->GetEnds();
				mRulerEnd0 = rulerEnds.first;
				mRulerEnd1 = rulerEnds.second;

				GetRoot()->AddChild(mRulerEnd0);
				mRulerEnd0->SetPosition(GetAbsolutePosition());

				AddChild(mRulerEnd1);
			}
			else if ((*o >= 0.5) && (*n < 0.5))
			{
				if (mRulerEnd1 && (mRulerEnd1->GetParent() == this))
				{
					auto rulerEnd1Position = mRulerEnd1->GetAbsolutePosition();

					mRulerEnd1->SetParent(GetRoot());
					mRulerEnd1->SetPosition(rulerEnd1Position);
				}
			}
		}
	);

	auto renderModels = GetRenderModels();

	if (renderModels.count("status"))
	{
		auto statusRenderModel = renderModels.at("status");

		statusRenderModel->SetIsAutoVisibility(false);
		statusRenderModel->SetSpecifiedVisible(true);
		mStatusLabel = statusRenderModel->AddChildUnowned(make_unique<Label>("Status Label", "N 00%"));
		mStatusLabel->SetPosition(0*m, 0*m, 0.01*m);
		mStatusLabel->SetOrientation(rotz_quat(2 * acos(0.0)));
	}
}

Handedness OpenvrController::GetHandedness()
{
	switch (mViewer->mOpenvrSystem->GetControllerRoleForTrackedDeviceIndex(mIndex))
	{
		case vr::ETrackedControllerRole::TrackedControllerRole_Invalid:
		case vr::ETrackedControllerRole::TrackedControllerRole_OptOut:
			return Handedness::None;
		case vr::ETrackedControllerRole::TrackedControllerRole_LeftHand:
			return Handedness::LeftHanded;
		case vr::ETrackedControllerRole::TrackedControllerRole_RightHand:
			return Handedness::RightHanded;
	}

	return Handedness::None;
}

static utf8 GetDebugText(uint32_t eventType, const vr::VREvent_Controller_t &data, const vr::VRControllerState_t &state)
{
	utf8 debugText = "";

	switch (vr::EVREventType(eventType))
	{
		case vr::VREvent_ButtonPress:
			debugText += "Press";
			break;
		case vr::VREvent_ButtonUnpress:
			debugText += "Unpress";
			break;
		case vr::VREvent_ButtonTouch:
			debugText += "Touch";
			break;
		case vr::VREvent_ButtonUntouch:
			debugText += "Untouch";
			break;
		default:
			debugText += "?";
			break;
	}

	debugText += "\n";

	switch (vr::EVRButtonId(data.button))
	{
		case vr::k_EButton_System:
			debugText += "System";
			break;
		case vr::k_EButton_ApplicationMenu:
			debugText += "Menu";
			break;
		case vr::k_EButton_Grip:
			debugText += "Grip";
			break;
		case vr::k_EButton_DPad_Left:
			debugText += "D Pad Left";
			break;
		case vr::k_EButton_DPad_Up:
			debugText += "D Pad Up";
			break;
		case vr::k_EButton_DPad_Right:
			debugText += "D Pad Right";
			break;
		case vr::k_EButton_DPad_Down:
			debugText += "D Pad Down";
			break;
		case vr::k_EButton_A:
			debugText += "A";
			break;
		case vr::k_EButton_ProximitySensor:
			debugText += "Proximity Sensor";
			break;
		case vr::k_EButton_Axis0:
			debugText += "Touch Pad (Axis 0)";
			break;
		case vr::k_EButton_Axis1:
			debugText += "Trigger (Axis 1)";
			break;
		case vr::k_EButton_Axis2:
			debugText += "Axis 2";
			break;
		case vr::k_EButton_Axis3:
			debugText += "Axis 3";
			break;
		case vr::k_EButton_Axis4:
			debugText += "Axis 4";
			break;
		default:
			debugText += "?";
			break;
	}

	debugText += "\n";

	switch (vr::EVRButtonId(data.button))
	{
		case vr::k_EButton_System:
		case vr::k_EButton_ApplicationMenu:
		case vr::k_EButton_Grip:
		case vr::k_EButton_DPad_Left:
		case vr::k_EButton_DPad_Up:
		case vr::k_EButton_DPad_Right:
		case vr::k_EButton_DPad_Down:
		case vr::k_EButton_A:
		{
			auto mask = ButtonMaskFromId(vr::EVRButtonId(data.button));

			if ((state.ulButtonTouched & mask) > 0)
				debugText += "t";
			else
				debugText += "-";

			if ((state.ulButtonPressed & mask) > 0)
				debugText += "p";
			else
				debugText += "-";
		}
			break;
		case vr::k_EButton_ProximitySensor:
			debugText += "?";
			break;
		case vr::k_EButton_Axis0:
		case vr::k_EButton_Axis1:
		case vr::k_EButton_Axis2:
		case vr::k_EButton_Axis3:
		case vr::k_EButton_Axis4:
		{
			auto axis = state.rAxis[data.button - vr::k_EButton_Axis0];
			debugText += to_string(axis.x) + ", " + to_string(axis.y);
		}
			break;
		default:
			debugText += "?";
			break;
	}

	return debugText;
}

namespace
{
	constexpr auto cTouchRadius = 0.0*m;
}

void OpenvrController::Update()
{
	OpenvrTrackedEntity::Update();

	if (mRulerEnd0 && mRulerEnd1)
	{
		const auto distance = mag(mRulerEnd1->GetAbsolutePosition() - mRulerEnd0->GetAbsolutePosition());

		mDebugLabel->SetValue(std::to_string(distance / si::meters));
	}

	mDebugLabel->SetPosition(0*m, Y(mDebugLabel->GetSize())/2, 0*m);

	if (mStatusLabel)
	{
		utf8 status;

		switch (GetHandedness())
		{
			case Handedness::None:
				status += "N";
				break;
			case Handedness::LeftHanded:
				status += "L";
				break;
			case Handedness::RightHanded:
				status += "R";
				break;
		}

		auto battery = int(100 * GetBatteryRatio());

		if (battery >= 100)
			status += std::to_string(battery);
		else if (battery >= 10)
			status += " " + std::to_string(battery);
		else
			status += "  " + std::to_string(battery);

		status += "%";

		mStatusLabel->SetValue(status);
	}

	vr::VRControllerState_t state;

	if (mViewer->mOpenvrSystem->GetControllerState(mIndex, &state, sizeof(state)))
	{
		if (state.ulButtonTouched & vr::ButtonMaskFromId(vr::EVRButtonId(vr::EVRButtonId::k_EButton_Axis0)))
			mComponentValues->GetSource(gTouchpadTouchTrackPath)->SetValue(vec<double, 2>({ state.rAxis[0].x, state.rAxis[0].y }));

		mComponentValues->GetSource(gTriggerPressPath)->SetValue({state.rAxis[1].x});
	}

	auto absPose = GetAbsolutePose();

	if (mXrGesturePointing)
	{
		Unicorn::Xr::Geometry::Ray ray;
		ray.Start = absPose.Position;
		ray.Direction = absPose.Orientation * vec<double, 3>{ 0, 0, -1 };

		mXrGesturePointing->SetRay(ray);
	}

	if (mXrGestureTouch)
		mXrGestureTouch->SetSphere(Sphere(absPose.Position, cTouchRadius));

	if (mXrGesturePush)
	{
		auto delta = absPose.Position - mXrGesturePush->GetPose().Position;

		mXrGesturePush->SetPose(absPose);
		mXrGesturePush->SetDirection(normalized(delta + absPose.Orientation * vec<Length, 3>{ 0, 0, -2*m }));
	}

	if (mXrGestureGrab)
	{
		mXrGestureGrab->SetPose(absPose);
		mXrGestureGrab->SetRadius(0);
	}

	// HACK: This is a hack. Use events instead.
	if (auto root = GetRoot())
	{
		root->InjectGesture(mXrGesturePointing);

		if (mXrGestureTouch)
			root->InjectGesture(mXrGestureTouch);

		if (mXrGestureGrab)
			root->InjectGesture(mXrGestureGrab);

		if (mXrGesturePush)
			root->InjectGesture(mXrGesturePush);
	}
}

void OpenvrController::HandleOpenvrEvent(uint32_t eventType, const vr::VREvent_Controller_t &data)
{
	bool gotState = false;
	vr::VRControllerState_t state;

	if (mViewer->mOpenvrSystem->GetControllerState(mIndex, &state, sizeof(state)))
		gotState = true;

	auto button = vr::EVRButtonId(data.button);

	switch (button)
	{
		//case vr::k_EButton_System:
		case vr::k_EButton_ApplicationMenu:
		case vr::k_EButton_Grip:
		//case vr::k_EButton_DPad_Left:
		//case vr::k_EButton_DPad_Up:
		//case vr::k_EButton_DPad_Right:
		//case vr::k_EButton_DPad_Down:
		//case vr::k_EButton_A:
			switch (vr::EVREventType(eventType))
			{
				case vr::VREvent_ButtonPress:
					mComponentValues->GetSource(GetButtonClickPath(button))->SetValue(true);
					break;
				case vr::VREvent_ButtonUnpress:
					mComponentValues->GetSource(GetButtonClickPath(button))->SetValue(false);
					break;
				case vr::VREvent_ButtonTouch:
				case vr::VREvent_ButtonUntouch:
					break;
				default:
					break;
			}
			break;
		//case vr::k_EButton_ProximitySensor:
		case vr::k_EButton_Axis0:
			switch (vr::EVREventType(eventType))
			{
				case vr::VREvent_ButtonPress:
					mComponentValues->GetSource(gTouchpadClickPath)->SetValue(true);
					break;
				case vr::VREvent_ButtonUnpress:
					mComponentValues->GetSource(gTouchpadClickPath)->SetValue(false);
					break;
				case vr::VREvent_ButtonTouch:
					mComponentValues->GetSource(gTouchpadTouchTrackPath)->SetValue(vec<double, 2>({ state.rAxis[0].x, state.rAxis[0].y }));
					break;
				case vr::VREvent_ButtonUntouch:
					mComponentValues->GetSource(gTouchpadTouchTrackPath)->SetValue(nullopt);
					break;
				default:
					break;
			}
			break;
		//case vr::k_EButton_Axis1:
		//case vr::k_EButton_Axis2:
		//case vr::k_EButton_Axis3:
		//case vr::k_EButton_Axis4:
		case vr::k_EButton_Max:
		default:
			break;
	}
}
