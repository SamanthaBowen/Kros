#include "SpaceRelation.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;

namespace
{
	template <typename T>
	optional<vec<T, 3>> Offset
	(
		const optional<vec<T, 3>> &base,
		const quat<double> &orientation,
		const optional<vec<T, 3>> &offset
	)
	{
		if (base and offset)
			return *base + (orientation * *offset);
		else
			return nullopt;
	}

	template <typename T>
	optional<vec<T, 3>> Relative
	(
		const optional<vec<T, 3>> &vector,
		const quat<double> &orientation,
		const optional<vec<T, 3>> &base
	)
	{
		if (vector and base)
			return inverse(orientation) * (*vector - *base);
		else
			return nullopt;
	}

	template <typename T>
	vec<T, 3> ZeroVec3()
	{
		return { T::from_value(0.0), T::from_value(0.0), T::from_value(0.0) };
	}

	vec<AngularVelocity, 3> ZeroAngularVelocity3d() { return ZeroVec3<AngularVelocity>(); }
	vec<AngularAcceleration, 3> ZeroAngularAcceleration3d() { return ZeroVec3<AngularAcceleration>(); }
}

SpaceRelation::SpaceRelation() :
	Position(zero_vec<Length, 3>()),
	Orientation(identity_quat<double>()),
	LinearVelocity(zero_vec<Velocity, 3>()),
	LinearAcceleration(zero_vec<Acceleration, 3>()),
	AngularVelocity(ZeroAngularVelocity3d()),
	AngularAcceleration(ZeroAngularAcceleration3d())
{
}

SpaceRelation::SpaceRelation(const Pose &pose) :
	Position(pose.Position),
	Orientation(pose.Orientation),
	LinearVelocity(zero_vec<Velocity, 3>()),
	LinearAcceleration(zero_vec<Acceleration, 3>()),
	AngularVelocity(ZeroAngularVelocity3d()),
	AngularAcceleration(ZeroAngularAcceleration3d())
{
}

SpaceRelation SpaceRelation::OffsetBy(const SpaceRelation &offset) const
{
	SpaceRelation result;
	const auto pose = GetPose();

	if (pose)
	{
		const auto resultPose =
			pose->OffsetBy
			(
				Pose
				(
					offset.Position.value_or(zero_vec<Length, 3>()),
					offset.Orientation.value_or(identity_quat<double>())
				)
			);

		result.Position = offset.Position ? make_optional(resultPose.Position) : nullopt;
	}
	else if (offset.Position == zero_vec<Length, 3>())
		result.Position = Position;
	else
		result.Position = nullopt;

	if (Orientation)
	{
		const auto orientation = *Orientation;

		// TODO: Verify that this is correct math.

		result.Orientation =
			offset.Orientation ? make_optional(orientation * *(offset.Orientation)) : nullopt;

		result.LinearVelocity = Offset(LinearVelocity, orientation, offset.LinearVelocity);
		result.LinearAcceleration = Offset(LinearAcceleration, orientation, offset.LinearAcceleration);
		result.AngularVelocity = Offset(AngularVelocity, orientation, offset.AngularVelocity);
		result.AngularAcceleration = Offset(AngularAcceleration, orientation, offset.AngularAcceleration);
	}
	else if (offset.Orientation == identity_quat<double>())
	{
		result.Orientation = Orientation;

		if (offset.LinearVelocity == zero_vec<Velocity, 3>())
			result.LinearVelocity = LinearVelocity;
		else
			result.LinearVelocity = nullopt;

		if (offset.LinearAcceleration == zero_vec<Acceleration, 3>())
			result.LinearAcceleration = LinearAcceleration;
		else
			result.LinearAcceleration = nullopt;

		if (offset.AngularVelocity == ZeroAngularVelocity3d())
			result.AngularVelocity = AngularVelocity;
		else
			result.AngularVelocity = nullopt;

		if (offset.AngularAcceleration == ZeroAngularAcceleration3d())
			result.AngularAcceleration = AngularAcceleration;
		else
			result.AngularAcceleration = nullopt;
	}
	else
	{
		result.Orientation = nullopt;
		result.LinearVelocity = nullopt;
		result.LinearAcceleration = nullopt;
		result.AngularVelocity = nullopt;
		result.AngularAcceleration = nullopt;
	}

	return result;
}

SpaceRelation SpaceRelation::OffsetBy(const Pose &offset) const
{
	return OffsetBy(SpaceRelation(offset));
}

SpaceRelation SpaceRelation::RelativeTo(const SpaceRelation &base) const
{
	SpaceRelation result;
	const auto basePose = base.GetPose();

	if (basePose)
	{
		const auto resultPose =
			Pose
			(
				Position.value_or(zero_vec<Length, 3>()),
				Orientation.value_or(identity_quat<double>())
			).RelativeTo(*basePose);

		result.Position = Position ? make_optional(resultPose.Position) : nullopt;
	}
	else if (Position == base.Position)
		result.Position = base.Position;
	else
		result.Position = nullopt;

	if (base.Orientation)
	{
		const auto baseOrientation = *(base.Orientation);

		// TODO: Verify that this is correct math.

		result.Orientation =
			Orientation ? make_optional(inverse(baseOrientation) * *Orientation) : nullopt;

		result.LinearVelocity = Relative(LinearVelocity, baseOrientation, base.LinearVelocity);
		result.LinearAcceleration = Relative(LinearAcceleration, baseOrientation, base.LinearAcceleration);
		result.AngularVelocity = Relative(AngularVelocity, baseOrientation, base.AngularVelocity);
		result.AngularAcceleration = Relative(AngularAcceleration, baseOrientation, base.AngularAcceleration);
	}
	else if (base.Orientation and (Orientation == *(base.Orientation)))
	{
		result.Orientation = Orientation;

		if (base.LinearVelocity and (LinearVelocity == *(base.LinearVelocity)))
			result.LinearVelocity = LinearVelocity;
		else
			result.LinearVelocity = nullopt;

		if (base.LinearAcceleration and (LinearAcceleration == *(base.LinearAcceleration)))
			result.LinearAcceleration = LinearAcceleration;
		else
			result.LinearAcceleration = nullopt;

		if (base.AngularVelocity and (AngularVelocity == *(base.AngularVelocity)))
			result.AngularVelocity = AngularVelocity;
		else
			result.AngularVelocity = nullopt;

		if (base.AngularAcceleration and (AngularAcceleration == *(base.AngularAcceleration)))
			result.AngularAcceleration = AngularAcceleration;
		else
			result.AngularAcceleration = nullopt;
	}
	else
	{
		result.Orientation = nullopt;
		result.LinearVelocity = nullopt;
		result.LinearAcceleration = nullopt;
		result.AngularVelocity = nullopt;
		result.AngularAcceleration = nullopt;
	}

	return result;
}
