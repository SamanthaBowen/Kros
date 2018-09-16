#include "OpenvrTrackingReference.hpp"

using namespace std;

using namespace Unicorn::Sdk::Simulator::Viewers::Openvr;

OpenvrTrackingReference::OpenvrTrackingReference(const shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Tracking Reference", viewer, index)
{
}
