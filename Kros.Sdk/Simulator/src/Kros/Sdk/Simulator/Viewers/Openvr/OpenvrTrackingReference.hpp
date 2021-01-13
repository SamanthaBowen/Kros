#ifndef Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrTrackingReference_hpp
#define Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrTrackingReference_hpp

#ifdef UNICORN_WITH_OPENVR

#include "OpenvrTrackedEntity.hpp"

namespace Unicorn::Sdk::Simulator::Viewers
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

#endif // #ifdef UNICORN_WITH_OPENVR

#endif
