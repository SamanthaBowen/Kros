#ifndef Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrController_hpp
#define Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrController_hpp

#include "OpenvrTrackedEntity.hpp"

#include <Unicorn/Xr/Handedness.hpp>
#include <Unicorn/Xr/Widgets/Features/Label.hpp>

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
		class RulerEdge;
		class RulerEnd;
	}
}

namespace Unicorn::Sdk::Simulator::Viewers::Openvr
{
	class OpenvrRenderModel;

	class OpenvrController :
		public OpenvrTrackedEntity
	{
		friend class Viewers::OpenvrSimulatorViewer;
		friend class Openvr::OpenvrRenderModel;

		public:
			Xr::Handedness GetHandedness();

			const std::shared_ptr<Xr::Widgets::Features::Label> &GetDebugLabel();
		protected:
			OpenvrController(const std::shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index);
		private:
			class ComponentValues;

			std::unique_ptr<ComponentValues> mComponentValues;

			std::shared_ptr<Xr::detail::Parts::Cube> mCube;
			std::shared_ptr<Xr::Widgets::Features::Label> mDebugLabel;
			std::shared_ptr<Xr::Widgets::Features::Label> mStatusLabel;

			std::shared_ptr<Xr::Widgets::RulerEdge> mRulerEdge;
			std::shared_ptr<Xr::Widgets::RulerEnd> mRulerEnd0;
			std::shared_ptr<Xr::Widgets::RulerEnd> mRulerEnd1;

			std::shared_ptr<Xr::Gestures::AbsolutePointing> mXrGesturePointing;
			std::shared_ptr<Xr::Gestures::AbsoluteTouch> mXrGestureTouch;
			std::shared_ptr<Xr::Gestures::AbsolutePush> mXrGesturePush;
			std::shared_ptr<Xr::Gestures::AbsoluteGrab> mXrGestureGrab;

			virtual void Update() override;
			void HandleOpenvrEvent(uint32_t eventType, const vr::VREvent_Controller_t &data);
	};

	inline const std::shared_ptr<Xr::Widgets::Features::Label> &OpenvrController::GetDebugLabel()
	{
		return mDebugLabel;
	}
}

#endif
