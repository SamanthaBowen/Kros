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

#include "SpaceOrigin.hpp"

#include <boost/units/systems/si/plane_angle.hpp>
#include <boost/units/systems/si/time.hpp>

using namespace std;
using namespace std::chrono;

using namespace boost::qvm;
using namespace boost::units;
using namespace boost::units::si;

using namespace Kros::XrUi::Geometry;

shared_ptr<const SpaceOrigin> SpaceOrigin::GetCommonOrigin
(
	const shared_ptr<const SpaceOrigin>& left,
	const shared_ptr<const SpaceOrigin>& right
)
{
	if (left)
		return left->GetCommonOrigin(right);
	else
		return nullptr;
}

SpaceOrigin::SpaceOrigin() :
	mOrigin(nullptr),
	mLastRelationReport(SpaceRelationReport(steady_clock::now(), SpaceRelation::GetNoRelation()))
{
}

shared_ptr<const SpaceOrigin> SpaceOrigin::GetCommonOrigin(const shared_ptr<const SpaceOrigin>& other) const
{
	// TODO: Make this more efficient?

	if (this == other.get())
		return other;
	else if (GetIsRoot() and other->GetIsRoot())
		return nullptr;
	else
	{
		vector<const SpaceOrigin *> origins;
		vector<const SpaceOrigin *> otherOrigins;

		for (auto itr = this; itr != nullptr; itr = itr->mOrigin.get())
			origins.push_back(itr);

		for (auto itr = other.get(); itr != nullptr; itr = itr->mOrigin.get())
			otherOrigins.push_back(itr);

		decltype(origins)::reverse_iterator originsItr;
		decltype(otherOrigins)::reverse_iterator otherOriginsItr;
		const SpaceOrigin *commonOrigin = nullptr;

		// Keep setting the common origin until we encounter origins that aren't common.
		for
		(
			originsItr = origins.rbegin(), otherOriginsItr = otherOrigins.rbegin();
			(originsItr != origins.rend()) and (otherOriginsItr != otherOrigins.rend());
			++originsItr, ++otherOriginsItr
		)
		{
			if (*originsItr == *otherOriginsItr)
				commonOrigin = *originsItr;
			else
				break;
		}

		return commonOrigin ? commonOrigin->shared_from_this() : nullptr;
	}
}

void SpaceOrigin::Update(Space origin, SpaceRelationReport relationReport)
{
	const auto timeDelta =
		quantity<si::time>::from_value
		(
			duration_cast<duration<double>>(relationReport.Time - mLastRelationReport.Time).count()
		);

	const auto newOrigin = origin.mOrigin;
	relationReport.Value = SpaceRelation::GetStaticRelation(origin.mOffset).OffsetBy(relationReport.Value);

	const auto oldRelation =
		Space(*this).RelativeTo(newOrigin);
	auto &newRelation = relationReport.Value;

	// TODO: Is this velocity and acceleration deduction correct?

	if (oldRelation.Position and newRelation.Position and !newRelation.LinearVelocity)
	{
		const auto positionDelta = *newRelation.Position - *oldRelation.Position;

		if (oldRelation.LinearVelocity)
			newRelation.LinearVelocity = 2 * (positionDelta/timeDelta) - *oldRelation.LinearVelocity;
		else
			newRelation.LinearVelocity = positionDelta/timeDelta;
	}

	if (oldRelation.LinearVelocity and newRelation.LinearVelocity and !newRelation.LinearAcceleration)
	{
		newRelation.LinearAcceleration =
			(*newRelation.LinearVelocity - *oldRelation.LinearVelocity)/timeDelta;
	}

	if (oldRelation.Orientation and newRelation.Orientation and !newRelation.AngularVelocity)
	{
		const auto orientationDelta = inverse(*oldRelation.Orientation) * *newRelation.Orientation;
		const quantity<plane_angle> angularPositionDeltaAngle =
			quantity<plane_angle>::from_value(2*acos(S(orientationDelta)));

		vec<double, 3> angularPositionDeltaAxis =
			{
				X(orientationDelta), Y(orientationDelta), Z(orientationDelta)
			};
		angularPositionDeltaAxis /= sin(angularPositionDeltaAngle.value()/2);

		const vec<quantity<plane_angle>, 3> angularPositionDelta =
			angularPositionDeltaAngle*angularPositionDeltaAxis;

		if (oldRelation.AngularVelocity)
			newRelation.AngularVelocity = 2 * (angularPositionDelta/timeDelta) - *oldRelation.AngularVelocity;
		else
			newRelation.AngularVelocity = angularPositionDelta/timeDelta;
	}

	if (oldRelation.AngularVelocity and newRelation.AngularVelocity and !newRelation.AngularAcceleration)
	{
		newRelation.AngularAcceleration =
			(*newRelation.AngularVelocity - *oldRelation.AngularVelocity)/timeDelta;
	}

	const auto oldOrigin = exchange(mOrigin, newOrigin);
	mLastRelationReport = relationReport;

	mChanged(oldOrigin != mOrigin);
}
