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

SpaceRelation SpaceRelation::GetStaticRelation(const Pose &pose)
{
	SpaceRelation result = GetIdentity();

	result.SetPose(pose);
	return result;
}

SpaceRelation SpaceRelation::GetDynamicRelation(const Pose &pose)
{
	SpaceRelation result = GetNoRelation();

	result.SetPose(pose);
	return result;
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

// TODO: Some of this is almost certainly wrong. Base angulars probably don't get translated to child linears.

SpaceRelation SpaceRelation::OffsetBy(const SpaceRelation &offset) const
{
	SpaceRelation result;

	if (Orientation)
	{
		if (Position and offset.Position)
			result.Position = (*Orientation * *offset.Position) + *Position;
		else
			result.Position = nullopt;

		if (offset.Orientation)
			result.Orientation = *Orientation * *offset.Orientation;
		else
			result.Orientation = nullopt;

		if (AngularVelocity)
		{
			if (LinearVelocity and offset.LinearVelocity and offset.Position)
			{
				result.LinearVelocity =
					cross(*AngularVelocity, (*Orientation * *offset.Position)) +
					(*Orientation * *offset.LinearVelocity) +
					*LinearVelocity;
			}
			else
				result.LinearVelocity = nullopt;

			if (offset.AngularVelocity)
				result.AngularVelocity = (*Orientation * *offset.AngularVelocity) + *AngularVelocity;
			else
				result.AngularVelocity = nullopt;
		}
		else
		{
			result.LinearVelocity = nullopt;
			result.AngularVelocity = nullopt;
		}

		if (AngularAcceleration)
		{
			if (LinearAcceleration and offset.LinearAcceleration and offset.Position)
			{
				result.LinearAcceleration =
					cross(*AngularAcceleration, (*Orientation * *offset.Position)) +
					(*Orientation * *offset.LinearAcceleration) +
					*LinearAcceleration;
			}
			else
				result.LinearAcceleration = nullopt;

			if (offset.AngularAcceleration)
				result.AngularAcceleration = (*Orientation * *offset.AngularAcceleration) + *AngularAcceleration;
			else
				result.AngularAcceleration = nullopt;
		}
		else
		{
			result.LinearAcceleration = nullopt;
			result.AngularAcceleration = nullopt;
		}
	}
	else
	{
		result.Position = nullopt;
		result.Orientation = nullopt;
		result.LinearVelocity = nullopt;
		result.LinearAcceleration = nullopt;
		result.AngularVelocity = nullopt;
		result.AngularAcceleration = nullopt;
	}

	return result;
}

SpaceRelation SpaceRelation::RelativeTo(const SpaceRelation &base) const
{
	SpaceRelation result;

	if (base.Orientation)
	{
		const auto baseOrientationInverse = inverse(*base.Orientation);

		if (Position and base.Position)
			result.Position = baseOrientationInverse * (*Position - *base.Position);
		else
			result.Position = nullopt;

		if (Orientation)
			result.Orientation = baseOrientationInverse * *Orientation;
		else
			result.Orientation = nullopt;

		if (base.AngularVelocity)
		{
			if (LinearVelocity and base.LinearVelocity and result.Position)
			{
				result.LinearVelocity =
					baseOrientationInverse *
					(
						*LinearVelocity -
						cross(base.AngularVelocity, (*base.Orientation * result.Position)) -
						base.LinearVelocity
					);
			}
			else
				result.LinearVelocity = nullopt;

			if (AngularVelocity)
				result.AngularVelocity = baseOrientationInverse * (*AngularVelocity - *base.AngularVelocity);
			else
				result.AngularVelocity = nullopt;
		}
		else
		{
			result.LinearVelocity = nullopt;
			result.AngularVelocity = nullopt;
		}

		if (base.AngularAcceleration)
		{
			if (LinearAcceleration and base.LinearAcceleration and result.Position)
			{
				result.LinearAcceleration =
					baseOrientationInverse *
					(
						*LinearAcceleration -
						cross(base.AngularAcceleration, (*base.Orientation * result.Position)) -
						base.LinearAcceleration
					);
			}
			else
				result.LinearAcceleration = nullopt;

			if (AngularAcceleration)
				result.AngularAcceleration = baseOrientationInverse * (*AngularAcceleration - *base.AngularAcceleration);
			else
				result.AngularAcceleration = nullopt;
		}
		else
		{
			result.LinearAcceleration = nullopt;
			result.AngularAcceleration = nullopt;
		}
	}
	else
	{
		result.Position = nullopt;
		result.Orientation = nullopt;
		result.LinearVelocity = nullopt;
		result.LinearAcceleration = nullopt;
		result.AngularVelocity = nullopt;
		result.AngularAcceleration = nullopt;
	}

	return result;
}

SpaceRelation SpaceRelation::OffsetByStatic(const Pose &offset) const
{
	return OffsetBy(SpaceRelation::GetStaticRelation(offset));
}

SpaceRelation SpaceRelation::RelativeToStatic(const Pose &base) const
{
	return RelativeTo(SpaceRelation::GetStaticRelation(base));
}
