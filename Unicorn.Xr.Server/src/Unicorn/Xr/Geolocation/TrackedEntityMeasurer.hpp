#ifndef Unicorn_Xr_Geolocation_TrackedEntityMeasurer_hpp
#define Unicorn_Xr_Geolocation_TrackedEntityMeasurer_hpp

#include <Unicorn/Aux/Geolocation/RelativeMeasurer.hpp>

#include "Unicorn/Xr/Entity.hpp"

namespace Unicorn::Xr::Geolocation
{
	class TrackedEntityMeasurer :
		public Aux::Geolocation::RelativeMeasurer
	{
		public:
			TrackedEntityMeasurer(const std::shared_ptr<Aux::Geolocation::Measurer> &originMeasurer, const std::shared_ptr<Entity> &trackedEntity);

			using RelativeMeasurer::SetOriginMeasurer;
		private:
			std::shared_ptr<Entity> mTrackedEntity;

			void HandleTrackedEntityPoseChanged(const Pose &newPose);
	};
}

#endif
