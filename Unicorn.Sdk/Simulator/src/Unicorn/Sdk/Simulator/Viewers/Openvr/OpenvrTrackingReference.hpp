#ifndef Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrTrackingReference_hpp
#define Unicorn_Sdk_Simulator_Viewers_Openvr_OpenvrTrackingReference_hpp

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
				OpenvrTrackingReference(const std::shared_ptr<OpenvrViewer> &viewer, uint32_t index);
		};
	}
}

#endif
