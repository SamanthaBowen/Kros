#ifndef Kros_Sdk_Simulator_Viewers_Openvr_OpenvrTrackingReference_hpp
#define Kros_Sdk_Simulator_Viewers_Openvr_OpenvrTrackingReference_hpp

#ifdef KROS_WITH_OPENVR

#include "OpenvrTrackedEntity.hpp"

namespace Kros::Sdk::Simulator::Viewers
{
	class OpenvrViewer;

	namespace Openvr
	{
		class OpenvrTrackingReference :
			public OpenvrTrackedEntity
		{
			friend class Viewers::OpenvrViewer;

			protected:
				OpenvrTrackingReference(OpenvrViewer *viewer, uint32_t index);
		};
	}
}

#endif // #ifdef KROS_WITH_OPENVR

#endif
