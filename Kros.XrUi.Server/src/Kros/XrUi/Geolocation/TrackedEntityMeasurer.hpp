#ifndef Kros_XrUi_Geolocation_TrackedEntityMeasurer_hpp
#define Kros_XrUi_Geolocation_TrackedEntityMeasurer_hpp

#include <Kros/Aux/Geolocation/RelativeMeasurer.hpp>

#include "Kros/XrUi/Entity.hpp"

namespace Kros::XrUi::Geolocation
{
	//! \brief A Geolocation::RelativeMeasurer that uses the given Entity's Pose relative to its parent as the relative pose.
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
