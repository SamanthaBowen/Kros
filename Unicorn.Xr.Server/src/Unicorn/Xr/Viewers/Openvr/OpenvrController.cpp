#include "OpenvrController.hpp"

#include <openvr.h>

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Viewers;
using namespace Unicorn::Xr::Viewers::Openvr;

OpenvrController::OpenvrController(const shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Controller", viewer, index)
{
}

void OpenvrController::HandleOpenvrEvent(uint32_t eventType, const vr::VREvent_Controller_t &data)
{
	switch (vr::EVREventType(eventType))
	{
		case vr::VREvent_ButtonPress:
		case vr::VREvent_ButtonUnpress:
		case vr::VREvent_ButtonTouch:
		case vr::VREvent_ButtonUntouch:
			// TODO: Stuff.
			break;
	}
}
