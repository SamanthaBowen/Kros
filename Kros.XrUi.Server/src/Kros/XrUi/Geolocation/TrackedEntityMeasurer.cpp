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

#define BOOST_BIND_NO_PLACEHOLDERS

#include "TrackedEntityMeasurer.hpp"

using namespace std;
using namespace std::placeholders;

using namespace Kros::Aux::Geolocation;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geolocation;

TrackedEntityMeasurer::TrackedEntityMeasurer(const shared_ptr<Measurer> &originMeasurer, Entity *trackedEntity) :
	RelativeMeasurer(originMeasurer),
	mTrackedEntity(trackedEntity)
{
	mTrackedDestroyed =
		mTrackedEntity->AddDestroyedHandler
		(
			bind(&TrackedEntityMeasurer::HandleTrackedEntityDestroyed, this)
		);

	mTrackedPosedChanged =
		trackedEntity->AddPoseChangedHandler
		(
			bind(&TrackedEntityMeasurer::HandleTrackedEntityPoseChanged, this, _2)
		);

	HandleTrackedEntityPoseChanged(trackedEntity->GetPose());
}

void TrackedEntityMeasurer::HandleTrackedEntityDestroyed()
{
	mTrackedDestroyed.disconnect();
	mTrackedEntity = nullptr;
}

void TrackedEntityMeasurer::HandleTrackedEntityPoseChanged(const Pose &newPose)
{
	SetRelativePose(newPose);
}
