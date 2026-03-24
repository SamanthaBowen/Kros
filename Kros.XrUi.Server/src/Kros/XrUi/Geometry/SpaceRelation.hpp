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

#ifndef Kros_XrUi_Geometry_SpaceRelation_hpp
#define Kros_XrUi_Geometry_SpaceRelation_hpp

#include <optional>
#include "Kros/XrUi/Pose.hpp"
#include "Quantities.hpp"

namespace Kros::XrUi::Geometry
{
	//! \brief Describes a relation between two Spaces at some time point.
	struct SpaceRelation
	{
		/*!
			\brief Get the SpaceRelation that represents the static relation between spaces with no offset from each other.

			Position is at origin.
			Orientation is the identity rotation quaternion.
			Same as GetStaticRelation(Pose()).
		*/
		static SpaceRelation GetIdentity();

		/*!
			\brief Get the SpaceRelation that represents the static relation between spaces with the given offset.

			Linear Velocity, Linear Acceleration, Angular Velocity, and Angular Acceleration are all zero.
		*/
		static SpaceRelation GetStaticRelation(Pose pose);

		/*!
			\brief Get the SpaceRelation that represents the static relation between spaces with the given offset position and orientation.

			Linear Velocity, Linear Acceleration, Angular Velocity, and Angular Acceleration are all zero.
		*/
		static SpaceRelation GetStaticRelation(std::optional<boost::qvm::vec<Length, 3>> position, std::optional<boost::qvm::quat<double>> orientation);

		/*!
			\brief Get the SpaceRelation that represents a dyanmic relation between spaces.

			Linear Velocity, Linear Acceleration, Angular Velocity, and Angular Acceleration are all unavailable.
		*/
		static SpaceRelation GetDynamicRelation(Pose pose);

		/*!
			\brief Get the SpaceRelation that represents a dyanmic relation between spaces.

			Linear Acceleration, Angular Velocity, and Angular Acceleration are all unavailable.
		*/
		static SpaceRelation GetDynamicRelation
		(
			const Pose &pose, const boost::qvm::vec<Geometry::Velocity, 3> &linearVelocity
		);

		/*!
			\brief Get the SpaceRelation that represents a complete disconnect or unknown relation between spaces.

			Position and Orientation are both unavailable.
			Linear Velocity, Linear Acceleration, Angular Velocity, and Angular Acceleration are all unavailable.
		*/
		static SpaceRelation GetNoRelation();

		std::optional<boost::qvm::vec<Length, 3>> Position;
		std::optional<boost::qvm::quat<double>> Orientation;
		std::optional<boost::qvm::vec<Velocity, 3>> LinearVelocity;
		std::optional<boost::qvm::vec<Acceleration, 3>> LinearAcceleration;
		std::optional<boost::qvm::vec<AngularVelocity, 3>> AngularVelocity;
		std::optional<boost::qvm::vec<AngularAcceleration, 3>> AngularAcceleration;

		SpaceRelation();

		SpaceRelation OffsetBy(const SpaceRelation &offset) const;
		//SpaceRelation OffsetBy(const Pose &offset) const;
		SpaceRelation OffsetByStatic(const Pose &offset) const;

		SpaceRelation RelativeTo(const SpaceRelation &base) const;
		SpaceRelation RelativeToStatic(const Pose &base) const;

		/*!
			\brief Get the relative Pose, if available.

			Pose is only available if both Position and Orientation are available.
		*/
		std::optional<Pose> GetPose() const;

		void SetPose(const Pose &pose);
	};

	inline void swap(SpaceRelation &lhs, SpaceRelation &rhs)
	{
		swap(lhs.Position, rhs.Position);
		swap(lhs.Orientation, rhs.Orientation);
		swap(lhs.LinearVelocity, rhs.LinearVelocity);
		swap(lhs.LinearAcceleration, rhs.LinearAcceleration);
		swap(lhs.AngularVelocity, rhs.AngularVelocity);
		swap(lhs.AngularAcceleration, rhs.AngularAcceleration);
	}

	inline SpaceRelation SpaceRelation::GetIdentity()
	{
		return SpaceRelation();
	}

	inline SpaceRelation SpaceRelation::GetNoRelation()
	{
		SpaceRelation result;

		result.Position = std::nullopt;
		result.Orientation = std::nullopt;
		result.LinearVelocity = std::nullopt;
		result.LinearAcceleration = std::nullopt;
		result.AngularVelocity = std::nullopt;
		result.AngularAcceleration = std::nullopt;

		return result;
	}

	inline std::optional<Pose> SpaceRelation::GetPose() const
	{
		if (Position and Orientation)
			return Pose(*Position, *Orientation);
		else
			return std::nullopt;
	}

	inline void SpaceRelation::SetPose(const Pose &pose)
	{
		Position = pose.Position;
		Orientation = pose.Orientation;
	}
}

#endif
