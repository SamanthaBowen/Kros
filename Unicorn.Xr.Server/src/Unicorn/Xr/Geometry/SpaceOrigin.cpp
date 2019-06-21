#include "SpaceOrigin.hpp"

#include <boost/units/systems/si/plane_angle.hpp>
#include <boost/units/systems/si/time.hpp>

using namespace std;
using namespace std::chrono;

using namespace boost::qvm;
using namespace boost::units;
using namespace boost::units::si;

using namespace Unicorn::Xr::Geometry;

SpaceOrigin::SpaceOrigin() :
	mOrigin(nullptr),
	mLastRelationReport(SpaceRelationReport(steady_clock::now(), SpaceRelation::GetNoRelation()))
{
}

void SpaceOrigin::Update(Space origin, SpaceRelationReport relationReport)
{
	const auto timeDelta =
		quantity<si::time>::from_value
		(
			duration_cast<duration<double>>(relationReport.Time - mLastRelationReport.Time).count()
		);

	const auto originOrigin = origin.mOrigin;
	relationReport.Value = SpaceRelation::GetStaticRelation(origin.mOffset).OffsetBy(relationReport.Value);

	const auto oldRelation =
		Space(originOrigin).RelativeTo(Space(*this)).OffsetBy(mLastRelationReport.Value);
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

	const auto oldOrigin = exchange(mOrigin, originOrigin);
	mLastRelationReport = relationReport;

	if (mOrigin)
		mOriginChangedConnection = mOrigin->mChanged.connect([this]() { mChanged(); });
	else
		mOriginChangedConnection.disconnect();

	mChanged();
}
