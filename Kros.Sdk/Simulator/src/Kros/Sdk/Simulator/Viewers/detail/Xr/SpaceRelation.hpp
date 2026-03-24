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

#ifndef Xr_SpaceRelation_hpp
#define Xr_SpaceRelation_hpp

#include <optional>
#include <openxr/openxr.h>

//#include <Kros/XrUi/Geometry/SpaceRelation.hpp>

#include "Pose.hpp"
#include "Quaternion.hpp"
#include "Vector.hpp"

namespace Xr
{
	enum class SpaceLocationFlags :
		XrSpaceLocationFlags
	{
		OrientationValid	= XR_SPACE_LOCATION_ORIENTATION_VALID_BIT,
		PositionValid		= XR_SPACE_LOCATION_POSITION_VALID_BIT,
		OrientationTracked	= XR_SPACE_LOCATION_ORIENTATION_TRACKED_BIT,
		PositionTracked		= XR_SPACE_LOCATION_POSITION_TRACKED_BIT,
	};

	enum class SpaceVelocityFlags :
		XrSpaceVelocityFlags
	{
		LinearVelocityValid		= XR_SPACE_VELOCITY_LINEAR_VALID_BIT,
		AngularVelocityValid	= XR_SPACE_VELOCITY_ANGULAR_VALID_BIT,
	};

	constexpr SpaceLocationFlags operator &(SpaceLocationFlags lhs, SpaceLocationFlags rhs)
	{
		return SpaceLocationFlags(XrSpaceLocationFlags(lhs) & XrSpaceLocationFlags(rhs));
	}

	constexpr SpaceVelocityFlags operator &(SpaceVelocityFlags lhs, SpaceVelocityFlags rhs)
	{
		return SpaceVelocityFlags(XrSpaceVelocityFlags(lhs) & XrSpaceVelocityFlags(rhs));
	}

	class SpaceRelation
	{
		public:
			constexpr explicit SpaceRelation(const XrSpaceLocation &location, const XrSpaceVelocity &velocity);

			//operator Kros::XrUi::Geometry::SpaceRelation() const;

			constexpr SpaceLocationFlags GetLocationFlags() const;
			constexpr bool GetIsOrientationValid() const;
			constexpr std::optional<Quaternion> GetOrientation() const;
			constexpr bool GetIsPositionValid() const;
			constexpr std::optional<Vector3> GetPosition() const;
			constexpr std::optional<Pose> GetPose() const;

			constexpr SpaceVelocityFlags GetVelocityFlags() const;
			constexpr bool GetIsLinearVelocityValid() const;
			constexpr std::optional<Vector3> GetLinearVelocity() const;
			constexpr bool GetIsAngularVelocityValid() const;
			constexpr std::optional<Vector3> GetAngularVelocity() const;
		private:
			SpaceLocationFlags mLocationFlags;
			Pose mPose;
			SpaceVelocityFlags mVelocityFlags;
			Vector3 mLinearVelocity;
			Vector3 mAngularVelocity;
	};

	inline constexpr SpaceRelation::SpaceRelation(const XrSpaceLocation &location, const XrSpaceVelocity &velocity) :
		mLocationFlags(SpaceLocationFlags(location.locationFlags)),
		mPose(location.pose),
		mVelocityFlags(SpaceVelocityFlags(velocity.velocityFlags)),
		mLinearVelocity(velocity.linearVelocity),
		mAngularVelocity(velocity.angularVelocity)
	{
	}

	/*
	inline SpaceRelation::operator Kros::XrUi::Geometry::SpaceRelation() const
	{
		Kros::XrUi::Geometry::SpaceRelation relation;

		// TODO: Provide Tracked bits, somehow.

		if (GetIsOrientationValid())
			relation.Orientation = boost::qvm::quat<double>(mPose.orientation);
		if (GetIsPositionValid())
		{
			relation.Position =
				boost::qvm::vec<Kros::XrUi::Geometry::Length, 3>
				{
					mPose.position.x * boost::units::si::meters,
					mPose.position.y * boost::units::si::meters,
					mPose.position.z * boost::units::si::meters
				};
		}

		if (GetIsLinearVelocityValid())
		{
			relation.LinearVelocity =
				boost::qvm::vec<boost::units::quantity<boost::units::si::velocity>, 3>
				{
					mLinearVelocity.x * boost::units::si::meters / boost::units::si::second,
					mLinearVelocity.y * boost::units::si::meters / boost::units::si::second,
					mLinearVelocity.z * boost::units::si::meters / boost::units::si::second
				};
		}
		if (GetIsAngularVelocityValid())
		{
			relation.AngularVelocity =
				boost::qvm::vec<boost::units::quantity<boost::units::si::angular_velocity>, 3>
				{
					mAngularVelocity.x * boost::units::si::radians / boost::units::si::second,
					mAngularVelocity.y * boost::units::si::radians / boost::units::si::second,
					mAngularVelocity.z * boost::units::si::radians / boost::units::si::second
				};
		}

		return relation;
	}
	*/

	inline constexpr SpaceLocationFlags SpaceRelation::GetLocationFlags() const
	{
		return mLocationFlags;
	}

	inline constexpr bool SpaceRelation::GetIsOrientationValid() const
	{
		return XrSpaceLocationFlags(GetLocationFlags() & SpaceLocationFlags::OrientationValid);
	}

	inline constexpr bool SpaceRelation::GetIsPositionValid() const
	{
		return XrSpaceLocationFlags(GetLocationFlags() & SpaceLocationFlags::PositionValid);
	}

	inline constexpr std::optional<Quaternion> SpaceRelation::GetOrientation() const
	{
		if (GetIsOrientationValid())
			return mPose.GetOrientation();
		else
			return std::nullopt;
	}

	inline constexpr std::optional<Vector3> SpaceRelation::GetPosition() const
	{
		if (GetIsPositionValid())
			return mPose.GetPosition();
		else
			return std::nullopt;
	}

	inline constexpr std::optional<Pose> SpaceRelation::GetPose() const
	{
		if (GetIsOrientationValid() and GetIsPositionValid())
			return mPose;
		else
			return std::nullopt;
	}

	inline constexpr SpaceVelocityFlags SpaceRelation::GetVelocityFlags() const
	{
		return mVelocityFlags;
	}

	inline constexpr bool SpaceRelation::GetIsLinearVelocityValid() const
	{
		return XrSpaceVelocityFlags(GetVelocityFlags() & SpaceVelocityFlags::LinearVelocityValid);
	}

	inline constexpr bool SpaceRelation::GetIsAngularVelocityValid() const
	{
		return XrSpaceVelocityFlags(GetVelocityFlags() & SpaceVelocityFlags::AngularVelocityValid);
	}

	inline constexpr std::optional<Vector3> SpaceRelation::GetLinearVelocity() const
	{
		if (GetIsLinearVelocityValid())
			return mLinearVelocity;
		else
			return std::nullopt;
	}

	inline constexpr std::optional<Vector3> SpaceRelation::GetAngularVelocity() const
	{
		if (GetIsAngularVelocityValid())
			return mAngularVelocity;
		else
			return std::nullopt;
	}
}

#endif
