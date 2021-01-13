#ifdef KROS_WITH_OPENVR

#include "OpenvrTrackingReference.hpp"

using namespace std;
using namespace Kros::Sdk::Simulator::Viewers::Openvr;

OpenvrTrackingReference::OpenvrTrackingReference(OpenvrViewer *viewer, uint32_t index) :
	OpenvrTrackedEntity("Openvr Tracking Reference", viewer, index)
{
}

#endif // #ifdef KROS_WITH_OPENVR
