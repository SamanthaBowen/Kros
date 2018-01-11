#include "OpenvrController.hpp"

#include <openvr.h>

#include "../OpenvrSimulatorViewer.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Viewers;
using namespace Unicorn::Xr::Viewers::Openvr;
using namespace Unicorn::Xr::Widgets::Features;

namespace
{
	template <typename T = void>
	class Component;

	template <>
	class Component<void>
	{
	};

	template <typename T>
	class Component :
		public Component<void>
	{
	};
}

class OpenvrController::ComponentValues
{
	private:
		std::weak_ptr<OpenvrController> mController;
	public:
		ComponentValues(const std::shared_ptr<OpenvrController> &controller) :
			mController(controller)
		{
		}

		// TODO: template <typename T>
		// TODO: std::shared_ptr<StorageSource<T>> &GetSource();
		// TODO: template <typename T>
		// TODO: std::shared_ptr<Source<T>> &GetSource() const;
};

OpenvrController::OpenvrController(const shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Controller", viewer, index),
	mComponentValues(new ComponentValues(static_pointer_cast<OpenvrController>(shared_from_this()))),
	mDebugLabel(AddChild(yield_shared(new Label())))
{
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
			debugText += "Grip";
			break;
		case vr::k_EButton_DPad_Up:
			debugText += "Grip";
			break;
		case vr::k_EButton_DPad_Right:
			debugText += "Grip";
			break;
		case vr::k_EButton_DPad_Down:
			debugText += "Grip";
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

void OpenvrController::Update()
{
}

void OpenvrController::HandleOpenvrEvent(uint32_t eventType, const vr::VREvent_Controller_t &data)
{
	vr::VRControllerState_t state;

	if (mViewer.lock()->mOpenvrSystem->GetControllerState(mIndex, &state, sizeof(state)))
		mDebugLabel->SetValue(GetDebugText(eventType, data, state));

	switch (vr::EVREventType(eventType))
	{
		case vr::VREvent_ButtonPress:
		case vr::VREvent_ButtonUnpress:
		case vr::VREvent_ButtonTouch:
		case vr::VREvent_ButtonUntouch:
			// TODO: Stuff.
			break;
		default:
			break;
	}
}
