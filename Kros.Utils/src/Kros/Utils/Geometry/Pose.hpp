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

#ifndef Kros_Utils_Geometry_Pose_hpp
#define Kros_Utils_Geometry_Pose_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_operations.hpp>

#include <boost/qvm/map_mat_vec.hpp>
#include <boost/qvm/map_vec_mat.hpp>

#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/quat_operations.hpp>
#include <boost/qvm/quat_vec_operations.hpp>

#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec_operations.hpp>

#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

#include "Vec.hpp"

namespace Kros::Utils::Geometry
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief Represents a position and orientation.

		This uses the right-hand convention where positive X is rightwards, positive Y is upwards, and positive Z is backwards.
	*/
	struct Pose
	{
		using Length = boost::units::quantity<boost::units::si::length>;

		boost::qvm::vec<Length, 3> Position;	//!< The point in the parent space.
		boost::qvm::quat<double> Orientation;	//!< The orientation in the parent space.

		//! \brief Construct a pose at the center of the parent space with no rotation in the parent space
		Pose();

		Pose(boost::qvm::vec<Length, 3> position, boost::qvm::quat<double> orientation);

		//! \brief Construct a pose with the given position and with no rotation in the parent space.
		explicit Pose(boost::qvm::vec<Length, 3> position);

		//! \brief Construct a pose with the given orientation at the center of the parent space.
		explicit Pose(boost::qvm::quat<double> orientation);

		//! \brief Construct a pose with the given position and with no rotation in the parent space.
		explicit Pose(Length x, Length y, Length z);

		explicit Pose(Length x, Length y, Length z, boost::qvm::quat<double> orientation);

		bool operator==(const Pose &rhs) const;
		bool operator!=(const Pose &rhs) const;

		//! \return The absolute Pose of this space's child with offset.
		Pose OffsetBy(Pose offset) const;

		Pose OffsetBy(boost::qvm::vec<Length, 3> positionOffset) const;
		Pose OffsetBy(boost::qvm::quat<double> orientationOffset) const;

		//! \return If this Pose and origin are in the same space, this Pose transformed to origin's space.
		Pose RelativeTo(Pose origin) const;

		/*!
			Get the transformation matrix from the self/local space to the parent space.

			Since boost::qvm::mat can't have elements are different types, what should be length
			elements are converted to unitless numbers assumed to be in meters.

			\return The transformation matrix from the self/local space to the parent space.
		*/
		boost::qvm::mat<double, 4, 4> GetSelfToParentTransformationMatrix() const;

		/*!
			Get the transformation matrix from the parent space to the self/local space.

			Since boost::qvm::mat can't have elements are different types, what should be length
			elements are converted to unitless numbers assumed to be in meters.

			\return The transformation matrix from the parent space to the self/local space.
		*/
		boost::qvm::mat<double, 4, 4> GetParentToSelfTransformationMatrix() const;
	};

	Pose operator*(const boost::qvm::quat<double> &lhs, const Pose &rhs);

	std::string to_string(const Pose &pose);

	inline Pose::Pose() :
		Pose(boost::qvm::zero_vec<Length, 3>(), boost::qvm::identity_quat<double>())
	{
	}

	inline Pose::Pose(boost::qvm::vec<Length, 3> position, boost::qvm::quat<double> orientation) :
		Position(position),
		Orientation(orientation)
	{
	}

	inline Pose::Pose(boost::qvm::vec<Length, 3> position) :
		Pose(position, boost::qvm::identity_quat<double>())
	{
	}

	inline Pose::Pose(boost::qvm::quat<double> orientation) :
		Position(boost::qvm::zero_vec<Length, 3>()),
		Orientation(orientation)
	{
	}

	inline Pose::Pose(Length x, Length y, Length z) :
		Pose({ x, y, z }, boost::qvm::identity_quat<double>())
	{
	}

	inline Pose::Pose(Length x, Length y, Length z, boost::qvm::quat<double> orientation) :
		Pose({ x, y, z }, orientation)
	{
	}

	inline bool Pose::operator==(const Pose &rhs) const
	{
		return
			(Position == rhs.Position) &&
			(Orientation == rhs.Orientation);
	}

	inline bool Pose::operator!=(const Pose &rhs) const
	{
		return
			(Position != rhs.Position) ||
			(Orientation != rhs.Orientation);
	}

	inline void swap(Pose &lhs, Pose &rhs)
	{
		std::swap(lhs.Position, rhs.Position);
		std::swap(lhs.Orientation, rhs.Orientation);
	}
}

#endif
