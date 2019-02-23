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
			TrackedEntityMeasurer(const std::shared_ptr<Aux::Geolocation::Measurer> &originMeasurer, Entity *trackedEntity);

			using RelativeMeasurer::SetOriginMeasurer;

			Entity *GetTrackedEntity() const;
		private:
			Entity *mTrackedEntity;
			boost::signals2::scoped_connection mTrackedDestroyed;
			boost::signals2::scoped_connection mTrackedPosedChanged;

			void HandleTrackedEntityDestroyed();
			void HandleTrackedEntityPoseChanged(const Pose &newPose);
	};

	inline Entity *TrackedEntityMeasurer::GetTrackedEntity() const
	{
		return mTrackedEntity;
	}
}

#endif
