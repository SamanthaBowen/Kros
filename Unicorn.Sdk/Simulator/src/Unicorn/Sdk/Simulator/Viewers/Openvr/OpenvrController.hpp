#ifndef Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrController_hpp
#define Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrController_hpp

#ifdef UNICORN_WITH_OPENVR

#include <Unicorn/Utils/Id.hpp>
#include <Unicorn/Aux/Input/Controller.hpp>

#include <Unicorn/Xr/Handedness.hpp>
#include <Unicorn/Xr/Sources/Source.hpp>
#include <Unicorn/Xr/Widgets/RulerEdge.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>

#include "OpenvrTrackedEntity.hpp"

namespace vr
{
	struct VREvent_Controller_t;
	struct VRControllerState001_t;
}

namespace Unicorn::Xr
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

namespace Unicorn::Sdk::Simulator::Viewers::Openvr
{
	class OpenvrRenderModel;

	class OpenvrController :
		public OpenvrTrackedEntity, public Aux::Input::Controller
	{
		friend class Viewers::OpenvrViewer;
		friend class Openvr::OpenvrRenderModel;

		public:
			virtual ~OpenvrController() = default;

			Xr::Handedness GetHandedness();

			Xr::Widgets::Features::Label *GetDebugLabel();
		protected:
			OpenvrController(OpenvrViewer *viewer, uint32_t index);
			
			virtual void HandleThemeChanged() override;
		private:
			std::unique_ptr<Xr::detail::Parts::Cube> mCube;
			std::unique_ptr<Xr::Widgets::Features::Label> mDebugLabel;
			std::unique_ptr<Xr::Widgets::Features::Label> mStatusLabel;

			std::unique_ptr<Xr::Widgets::RulerEdge> mRulerEdge;
			Xr::Widgets::RulerEnd *mRulerEnd0;
			Xr::Widgets::RulerEnd *mRulerEnd1;

			std::shared_ptr<Xr::Gestures::AbsolutePointing> mXrGesturePointing;
			std::shared_ptr<Xr::Gestures::AbsoluteTouch> mXrGestureTouch;
			std::shared_ptr<Xr::Gestures::AbsolutePush> mXrGesturePush;
			std::shared_ptr<Xr::Gestures::AbsoluteGrab> mXrGestureGrab;

			virtual void Update() override;
			void HandleOpenvrEvent(uint32_t eventType, const vr::VREvent_Controller_t &data);
	};

	inline Xr::Widgets::Features::Label *OpenvrController::GetDebugLabel()
	{
		return mDebugLabel.get();
	}
}

#endif // #ifdef UNICORN_WITH_OPENVR

#endif
