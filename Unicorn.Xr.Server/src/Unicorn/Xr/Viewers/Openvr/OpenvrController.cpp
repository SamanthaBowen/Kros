#include "OpenvrController.hpp"

#include <optional>
#include <boost/uuid/nil_generator.hpp>
#include <openvr.h>
#include <Unicorn/Utils/unique_any_ptr.hpp>
#include <Unicorn/Utils/Id.hpp>

#include "../OpenvrSimulatorViewer.hpp"
#include "Unicorn/Xr/Sources/Source.hpp"
#include "Unicorn/Xr/Sources/StorageSource.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::uuids;
using namespace Unicorn::Utils;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Sources;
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
		public:
			const Id Id;

			inline Component(struct Id &&id) :
				Id(std::move(id))
			{
			}

			inline bool operator==(const Component &rhs) const
			{
				return Id == rhs.Id;
			}

			inline size_t hash_code() const
			{
				return Id.hash_code();
			}
	};

	template <typename T>
	class Component :
		public Component<void>
	{
		public:
			inline Component(struct Id &&id) :
				Component<void>(std::move(id))
			{
			}
	};
}

namespace std
{
	template <typename T>
	struct hash<Component<T>>
	{
		size_t operator()(const Component<T> &obj) const
		{
			return obj.hash_code();
		}
	};
}

class OpenvrController::ComponentValues
{
	private:
		std::weak_ptr<OpenvrController> mController;
		std::unordered_map<Component<void>, unique_any_ptr> mSources;

		void FillSources()
		{
		}

		template <typename T0, typename... TRemaining>
		void FillSources(const Component<T0> &c0, const Component<TRemaining> &... cr)
		{
			mSources.emplace(c0, new StorageSource<T0>);
			FillSources(cr...);
		}
	public:
		template <typename... Ts>
		ComponentValues(const std::shared_ptr<OpenvrController> &controller, const Component<Ts> &... components) :
			mController(controller)
		{
			FillSources(components...);
		}

		template <typename T>
		std::shared_ptr<Source<T>> GetSource(const Component<T> &component)
		{
			return
				std::shared_ptr
				(
					mController.lock(),
					static_cast<Source<T>*>(mSources.at(component).get())
				);
		}

		// TODO: template <typename T>
		// TODO: std::shared_ptr<Source<T>> GetSource() const;
};

namespace
{
	Component<bool> gMenuButtonComponent(Id(nil_uuid(), "0.Unicorn.Xr.Openvr.Controller.MenuButton"));
	Component<optional<vec<double, 2>>> gTouchpadComponent(Id(nil_uuid(), "0.Unicorn.Xr.Openvr.Controller.Touchpad"));
	Component<bool> gTouchpadPressComponent(Id(nil_uuid(), "0.Unicorn.Xr.Openvr.Controller.TouchpadButton"));
	Component<double> gTriggerComponent(Id(nil_uuid(), "0.Unicorn.Xr.Openvr.Controller.Trigger"));
}

OpenvrController::OpenvrController(const shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Controller", viewer, index),
	mComponentValues
	(
		new ComponentValues
		(
			static_pointer_cast<OpenvrController>(shared_from_this()),
			gMenuButtonComponent,
			gTouchpadComponent,
			gTouchpadPressComponent,
			gTriggerComponent
		)
	),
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
	vr::VRControllerState_t state;

	if (mViewer.lock()->mOpenvrSystem->GetControllerState(mIndex, &state, sizeof(state)))
	{
		if (state.ulButtonTouched & vr::ButtonMaskFromId(vr::EVRButtonId(vr::EVRButtonId::k_EButton_Axis0)))
			mComponentValues->GetSource(gTouchpadComponent)->SetValue(vec<double, 2>({state.rAxis[0].x, state.rAxis[0].y}));
	}

	auto menuButtonValue = mComponentValues->GetSource(gMenuButtonComponent)->GetValue();
	auto touchpadValue = mComponentValues->GetSource(gTouchpadComponent)->GetValue();
	auto touchpadButtonValue = mComponentValues->GetSource(gTouchpadPressComponent)->GetValue();

	utf8 debugText = "";

	if (menuButtonValue)
		debugText += "M";
	else
		debugText += "-";

	if (touchpadButtonValue)
		debugText += "T";
	else if (touchpadValue)
		debugText += "t";
	else
		debugText += "-";

	debugText += "\n";

	if (touchpadValue)
		debugText += "(" + std::to_string(X(*touchpadValue)) + ", " + std::to_string(Y(*touchpadValue)) + ")";
	else
		debugText += "()";

	mDebugLabel->SetValue(debugText);
	mDebugLabel->SetPosition(0, Y(mDebugLabel->GetSize())/2, 0);
}

void OpenvrController::HandleOpenvrEvent(uint32_t eventType, const vr::VREvent_Controller_t &data)
{
	vr::VRControllerState_t state;
	bool gotState = false;

	if (mViewer.lock()->mOpenvrSystem->GetControllerState(mIndex, &state, sizeof(state)))
		gotState = true;

	switch (vr::EVRButtonId(data.button))
	{
		//case vr::k_EButton_System:
		case vr::k_EButton_ApplicationMenu:
		//case vr::k_EButton_Grip:
		//case vr::k_EButton_DPad_Left:
		//case vr::k_EButton_DPad_Up:
		//case vr::k_EButton_DPad_Right:
		//case vr::k_EButton_DPad_Down:
		//case vr::k_EButton_A:
			switch (vr::EVREventType(eventType))
			{
				case vr::VREvent_ButtonPress:
					mComponentValues->GetSource(gMenuButtonComponent)->SetValue(true);
					break;
				case vr::VREvent_ButtonUnpress:
					mComponentValues->GetSource(gMenuButtonComponent)->SetValue(false);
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
					mComponentValues->GetSource(gTouchpadPressComponent)->SetValue(true);
					break;
				case vr::VREvent_ButtonUnpress:
					mComponentValues->GetSource(gTouchpadPressComponent)->SetValue(false);
					break;
				case vr::VREvent_ButtonTouch:
					if (gotState)
						mComponentValues->GetSource(gTouchpadComponent)->SetValue(vec<double, 2>({state.rAxis[0].x, state.rAxis[0].y}));
					else
						mComponentValues->GetSource(gTouchpadComponent)->SetValue(vec<double, 2>({0, 0}));
					break;
				case vr::VREvent_ButtonUntouch:
					mComponentValues->GetSource(gTouchpadComponent)->SetValue(nullopt);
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
			break;
	}
}
