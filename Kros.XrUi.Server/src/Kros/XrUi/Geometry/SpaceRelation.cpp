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

#include "SpaceRelation.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;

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

	vec<Velocity, 3> Cross(const vec<AngularVelocity, 3> &lhs, const vec<Length, 3> &rhs)
	{
		static_assert(is_assignable_v<Velocity, decltype(declval<AngularVelocity>() * declval<Length>())>);

		const vec<double, 3> lhsRaw = { X(lhs).value(), Y(lhs).value(), Z(lhs).value() };
		const vec<double, 3> rhsRaw = { X(rhs).value(), Y(rhs).value(), Z(rhs).value() };
		const vec<double, 3> resultRaw = cross(lhsRaw, rhsRaw);

		return
			{
				Velocity::from_value(X(resultRaw)),
				Velocity::from_value(Y(resultRaw)),
				Velocity::from_value(Z(resultRaw))
			};
	}

	vec<Acceleration, 3> Cross(const vec<AngularAcceleration, 3> &lhs, const vec<Length, 3> &rhs)
	{
		static_assert(is_assignable_v<Acceleration, decltype(declval<AngularAcceleration>() * declval<Length>())>);

		const vec<double, 3> lhsRaw = { X(lhs).value(), Y(lhs).value(), Z(lhs).value() };
		const vec<double, 3> rhsRaw = { X(rhs).value(), Y(rhs).value(), Z(rhs).value() };
		const vec<double, 3> resultRaw = cross(lhsRaw, rhsRaw);

		return
			{
				Acceleration::from_value(X(resultRaw)),
				Acceleration::from_value(Y(resultRaw)),
				Acceleration::from_value(Z(resultRaw))
			};
	}

	vec<AngularVelocity, 3> ZeroAngularVelocity3d() { return ZeroVec3<AngularVelocity>(); }
	vec<AngularAcceleration, 3> ZeroAngularAcceleration3d() { return ZeroVec3<AngularAcceleration>(); }
}

SpaceRelation SpaceRelation::GetStaticRelation(Pose pose)
{
	SpaceRelation result = GetIdentity();

	result.SetPose(pose);
	return result;
}

SpaceRelation SpaceRelation::GetStaticRelation(optional<vec<Length, 3>> position, optional<quat<double>> orientation)
{
	SpaceRelation result = GetIdentity();

	result.Position = position;
	result.Orientation = orientation;

	return result;
}

SpaceRelation SpaceRelation::GetDynamicRelation(Pose pose)
{
	SpaceRelation result = GetNoRelation();

	result.SetPose(pose);
	return result;
}

SpaceRelation SpaceRelation::GetDynamicRelation
(
	const Pose &pose, const vec<Velocity, 3> &linearVelocity
)
{
	SpaceRelation result = GetNoRelation();

	result.SetPose(pose);
	result.LinearVelocity = linearVelocity;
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
					Cross(*AngularVelocity, (*Orientation * *offset.Position)) +
					vec<Velocity, 3>(*Orientation * *offset.LinearVelocity) +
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
					Cross(*AngularAcceleration, (*Orientation * *offset.Position)) +
					vec<Acceleration, 3>(*Orientation * *offset.LinearAcceleration) +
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
						Cross(*base.AngularVelocity, (*base.Orientation * *result.Position)) -
						*base.LinearVelocity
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
						Cross(*base.AngularAcceleration, (*base.Orientation * *result.Position)) -
						*base.LinearAcceleration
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
