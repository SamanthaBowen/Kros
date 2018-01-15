#ifndef Unicorn_Xr_Viewers_Openvr_OpenvrController_hpp
#define Unicorn_Xr_Viewers_Openvr_OpenvrController_hpp

#include "OpenvrTrackedEntity.hpp"
#include "Unicorn/Xr/Widgets/Features/Label.hpp"

namespace vr
{
	struct VREvent_Controller_t;
}

namespace Unicorn
{
namespace Xr
{
	namespace Gestures
	{
		class AbsolutePointing;
		class AbsoluteTouch;
		class AbsoluteGrab;
		class AbsolutePush;
	}

	namespace Viewers
	{
		namespace Openvr
		{
			class OpenvrController :
				public OpenvrTrackedEntity
			{
				friend class Viewers::OpenvrSimulatorViewer;

				public:
					const std::shared_ptr<Widgets::Features::Label> &GetDebugLabel();
				protected:
					OpenvrController(const std::shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index);

					virtual void HandleSceneChanged() override;
				private:
					class ComponentValues;

					std::unique_ptr<ComponentValues> mComponentValues;

					Ogre::SceneNode *mOgreInner;
					Ogre::Entity *mOgreEntity;

					std::shared_ptr<Widgets::Features::Label> mDebugLabel;

					std::shared_ptr<Gestures::AbsolutePointing> mXrGesturePointing;
					std::shared_ptr<Gestures::AbsoluteTouch> mXrGestureTouch;
					std::shared_ptr<Gestures::AbsolutePush> mXrGesturePush;
					std::shared_ptr<Gestures::AbsoluteGrab> mXrGestureGrab;

					virtual void Update() override;
					void HandleOpenvrEvent(uint32_t eventType, const vr::VREvent_Controller_t &data);
			};

			inline const std::shared_ptr<Widgets::Features::Label> &OpenvrController::GetDebugLabel()
			{
				return mDebugLabel;
			}
		}
	}
}
}

#endif
