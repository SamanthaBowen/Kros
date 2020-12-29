#ifdef UNICORN_WITH_OPENVR

#include "OpenvrTrackingReference.hpp"

using namespace std;
using namespace Unicorn::Sdk::Simulator::Viewers::Openvr;

OpenvrTrackingReference::OpenvrTrackingReference(OpenvrViewer *viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Tracking Reference", viewer, index)
{
}

#endif // #ifdef UNICORN_WITH_OPENVR
