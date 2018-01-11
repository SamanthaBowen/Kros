#ifndef Unicorn_Xr_Viewers_Openvr_OpenvrController_hpp
#define Unicorn_Xr_Viewers_Openvr_OpenvrController_hpp

#include "OpenvrTrackedEntity.hpp"

namespace vr
{
	struct VREvent_Controller_t;
}

namespace Unicorn
{
namespace Xr
{
namespace Viewers
{
	namespace Openvr
	{
		class OpenvrController :
			public OpenvrTrackedEntity
		{
			friend class Viewers::OpenvrSimulatorViewer;

			protected:
				OpenvrController(const std::shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index);
			private:
				void HandleOpenvrEvent(uint32_t eventType, const vr::VREvent_Controller_t &data);
		};
	}
}
}
}

#endif
