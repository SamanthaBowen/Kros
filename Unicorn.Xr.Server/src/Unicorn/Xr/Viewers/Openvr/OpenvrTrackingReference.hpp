#ifndef Unicorn_Xr_Viewers_Openvr_OpenvrTrackingReference_hpp
#define Unicorn_Xr_Viewers_Openvr_OpenvrTrackingReference_hpp

#include "OpenvrTrackedEntity.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Viewers
{
	class OpenvrSimulatorViewer;

	namespace Openvr
	{
		class OpenvrTrackingReference :
			public OpenvrTrackedEntity
		{
			friend class Viewers::OpenvrSimulatorViewer;

			protected:
				OpenvrTrackingReference(const std::shared_ptr<OpenvrSimulatorViewer> &viewer, uint32_t index);
		};
	}
}
}
}

#endif
