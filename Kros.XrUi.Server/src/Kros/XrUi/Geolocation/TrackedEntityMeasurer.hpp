/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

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
