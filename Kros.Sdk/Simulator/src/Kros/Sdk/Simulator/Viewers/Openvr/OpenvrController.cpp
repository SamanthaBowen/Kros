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

#ifdef KROS_WITH_OPENVR

#include "OpenvrController.hpp"

#include <optional>
#include <boost/uuid/nil_generator.hpp>

#include <openvr.h>

#include <Kros/Utils/Math/Constants.hpp>
#include <Kros/Aux/Input/Components/Generic.hpp>

#include <Kros/XrUi/Root.hpp>

#include <Kros/XrUi/detail/Theme.hpp>
#include <Kros/XrUi/detail/Parts/Cube.hpp>

#include <Kros/XrUi/Gestures/Pointing.hpp>
#include <Kros/XrUi/Gestures/Touch.hpp>
#include <Kros/XrUi/Gestures/Push.hpp>
#include <Kros/XrUi/Gestures/Grab.hpp>

#include <Kros/XrUi/Reference/MeasurementUnits.hpp>
#include <Kros/XrUi/Scenes/Materials/SolidColorMaterial.hpp>
#include <Kros/XrUi/Sources/StorageSource.hpp>
#include <Kros/XrUi/Widgets/RulerEnd.hpp>

#include "../OpenvrViewer.hpp"
#include "OpenvrRenderModel.hpp"

using namespace std;

using namespace boost::qvm;
using namespace boost::units;
using namespace boost::uuids;

using namespace Kros::Utils;
using namespace Kros::Utils::Math;
using namespace Kros::Utils::Text;

using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::Aux::Input;
using namespace Kros::Aux::Input::Variables;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Sources;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::Features;

using namespace Kros::Sdk::Simulator::Viewers;
using namespace Kros::Sdk::Simulator::Viewers::Openvr;

namespace
{
	VariablePath<const bool> gMenuClickPath = Components::Generic::Menu / Components::Generic::Click;
	VariablePath<const optional<vec<double, 2>>> gTouchpadTouchTrackPath = Components::Generic::Trackpad / Components::Generic::TouchTrack;
	VariablePath<const bool> gTouchpadClickPath = Components::Generic::Trackpad / Components::Generic::Click;
	VariablePath<const double> gTriggerPressPath = Components::Generic::Trigger / Components::Generic::Press;
	VariablePath<const bool> gGripClickPath = Components::Generic::Grip / Components::Generic::Click;

	const VariablePath<const bool> &GetButtonClickPath(vr::EVRButtonId button)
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
				throw logic_error("Internal Kros Error: No corresponding Component for Openvr button.");
		}
	}

	template <typename T>
	shared_ptr<StorageVariable<T>> CastVariable(const shared_ptr<Variable<const T>> &variable)
	{
		return static_pointer_cast<StorageVariable<T>>(variable);
	}
}

OpenvrController::OpenvrController(OpenvrViewer *viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Controller", viewer, index),
	Controller
	(
		ControllerBuilder()
			.AddField(gMenuClickPath)
			.AddField(gTouchpadTouchTrackPath)
			.AddField(gTouchpadClickPath)
			.AddField(gTriggerPressPath)
			.AddField(gGripClickPath)
	),
	mCube(AddChildUnowned(make_unique<Cube>(vec<Length, 3>{ 1*cm, 1*cm, 1*cm }))),
	mDebugLabel(AddChildUnowned(make_unique<Label>("Debug Label", ""))),
	mStatusLabel(nullptr),
	mRulerEnd0(nullptr),
	mRulerEnd1(nullptr),
	mXrGesturePointing(make_shared<Gestures::AbsolutePointing>(viewer, GetSpace())),
	mXrGestureTouch(make_shared<Gestures::AbsoluteTouch>(viewer, GetSpace())),
	mXrGesturePush(make_shared<Gestures::AbsolutePush>(viewer, GetSpace()))
{
	mCube->SetMaterial(SolidColorMaterial(Color(1, 0, 0)));

	// Add grip handler.
	Access(gGripClickPath)->AddValueChangedHandler
	(
		[this](auto o, auto n)
		{
			if (!o and n)
			{
				// Begin Grab
				if (mViewer)
				{
					mXrGestureGrab = make_shared<AbsoluteGrab>
					(
						mViewer,
						GetSpace(), 0*m
					);
				}
			}
			else if (o and !n)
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
	Access(gTriggerPressPath)->AddValueChangedHandler
	(
		[this](auto o, auto n)
		{
			if ((o < 1.0) and (n >= 1.0))
			{
				if (mRulerEdge)
					mRulerEdge->GetRoot()->RemoveChild(mRulerEdge);
				if (mRulerEnd0)
					mRulerEnd0->GetRoot()->RemoveChild(mRulerEnd0);
				if (mRulerEnd1)
					mRulerEnd1->GetRoot()->RemoveChild(mRulerEnd1);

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
			else if ((o >= 0.5) && (n < 0.5))
			{
				if (mRulerEnd1 && (mRulerEnd1->GetParent() == this))
				{
					auto rulerEnd1Position = mRulerEnd1->GetAbsolutePosition();

					GetRoot()->AddChild(mRulerEnd1);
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
		statusRenderModel->SetSpecifiedIsPresented(true);
		mStatusLabel = statusRenderModel->AddChildUnowned(make_unique<Label>("Status Label", "N 00%"));
		mStatusLabel->SetPosition(0*m, 0*m, 0.01*m);
		mStatusLabel->SetOrientation(rotz_quat(2 * quarter_tau));
	}
}

Handedness OpenvrController::GetHandedness()
{
	switch (mViewer->GetOpenvrSystem()->GetControllerRoleForTrackedDeviceIndex(mIndex))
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

	if (mViewer->GetOpenvrSystem()->GetControllerState(mIndex, &state, sizeof(state)))
	{
		if (state.ulButtonTouched & vr::ButtonMaskFromId(vr::EVRButtonId(vr::EVRButtonId::k_EButton_Axis0)))
			CastVariable(Access(gTouchpadTouchTrackPath))->SetValue(vec<double, 2>({ state.rAxis[0].x, state.rAxis[0].y }));

		CastVariable(Access(gTriggerPressPath))->SetValue({state.rAxis[1].x});
	}

	const auto pose = GetPose();

	if (mXrGesturePointing)
	{
		Kros::Utils::Geometry::Ray ray(pose.Position, pose.Orientation * vec<double, 3>{ 0, 0, -1 });

		mXrGesturePointing->SetRay(ray);
	}

	if (mXrGestureTouch)
		mXrGestureTouch->SetSphere(Sphere(zero_vec<Length, 3>(), cTouchRadius));

	if (mXrGesturePush)
	{
		// TODO: get Velocity to use for push direction.
		// TODO: auto delta = absPose.Position - mXrGesturePush->GetPose().Position;

		mXrGesturePush->SetPose(Pose());
		//mXrGesturePush->SetDirection(normalized(delta + absPose.Orientation * vec<Length, 3>{ 0, 0, -2*m }));
		mXrGesturePush->SetDirection(normalized(vec<Length, 3>{ 0, 0, -2*m }));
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

	if (mViewer->GetOpenvrSystem()->GetControllerState(mIndex, &state, sizeof(state)))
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
					CastVariable(Access(GetButtonClickPath(button)))->SetValue(true);
					break;
				case vr::VREvent_ButtonUnpress:
					CastVariable(Access(GetButtonClickPath(button)))->SetValue(false);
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
					CastVariable(Access(gTouchpadClickPath))->SetValue(true);
					break;
				case vr::VREvent_ButtonUnpress:
					CastVariable(Access(gTouchpadClickPath))->SetValue(false);
					break;
				case vr::VREvent_ButtonTouch:
					CastVariable(Access(gTouchpadTouchTrackPath))->SetValue(vec<double, 2>({ state.rAxis[0].x, state.rAxis[0].y }));
					break;
				case vr::VREvent_ButtonUntouch:
					CastVariable(Access(gTouchpadTouchTrackPath))->SetValue(nullopt);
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

#endif
