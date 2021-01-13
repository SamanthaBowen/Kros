#ifndef Kros_Sdk_Simulator_Viewers_Openvr_OpenvrController_hpp
#define Kros_Sdk_Simulator_Viewers_Openvr_OpenvrController_hpp

#ifdef KROS_WITH_OPENVR

#include <Kros/Utils/Id.hpp>
#include <Kros/Aux/Input/Controller.hpp>

#include <Kros/XrUi/Handedness.hpp>
#include <Kros/XrUi/Sources/Source.hpp>
#include <Kros/XrUi/Widgets/RulerEdge.hpp>
#include <Kros/XrUi/Widgets/Features/Label.hpp>

#include "OpenvrTrackedEntity.hpp"

namespace vr
{
	struct VREvent_Controller_t;
	struct VRControllerState001_t;
}

namespace Kros::XrUi
{
	namespace detail::Parts
	{
		class Cube;
	}

	namespace Gestures
	{
		class AbsolutePointing;
		class AbsoluteTouch;
		class AbsoluteGrab;
		class AbsolutePush;
	}

	namespace Widgets
	{
		class RulerEnd;
	}
}

namespace Kros::Sdk::Simulator::Viewers::Openvr
{
	class OpenvrRenderModel;

	class OpenvrController :
		public OpenvrTrackedEntity, public Aux::Input::Controller
	{
		friend class Viewers::OpenvrViewer;
		friend class Openvr::OpenvrRenderModel;

		public:
			virtual ~OpenvrController() = default;

			XrUi::Handedness GetHandedness();

			XrUi::Widgets::Features::Label *GetDebugLabel();
		protected:
			OpenvrController(OpenvrViewer *viewer, uint32_t index);
			
			virtual void HandleThemeChanged() override;
		private:
			std::unique_ptr<XrUi::detail::Parts::Cube> mCube;
			std::unique_ptr<XrUi::Widgets::Features::Label> mDebugLabel;
			std::unique_ptr<XrUi::Widgets::Features::Label> mStatusLabel;

			std::unique_ptr<XrUi::Widgets::RulerEdge> mRulerEdge;
			XrUi::Widgets::RulerEnd *mRulerEnd0;
			XrUi::Widgets::RulerEnd *mRulerEnd1;

			std::shared_ptr<XrUi::Gestures::AbsolutePointing> mXrGesturePointing;
			std::shared_ptr<XrUi::Gestures::AbsoluteTouch> mXrGestureTouch;
			std::shared_ptr<XrUi::Gestures::AbsolutePush> mXrGesturePush;
			std::shared_ptr<XrUi::Gestures::AbsoluteGrab> mXrGestureGrab;

			virtual void Update() override;
			void HandleOpenvrEvent(uint32_t eventType, const vr::VREvent_Controller_t &data);
	};

	inline XrUi::Widgets::Features::Label *OpenvrController::GetDebugLabel()
	{
		return mDebugLabel.get();
	}
}

#endif // #ifdef KROS_WITH_OPENVR

#endif
