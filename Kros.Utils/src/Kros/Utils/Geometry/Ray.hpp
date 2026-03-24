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

#ifndef Kros_Utils_Geometry_Ray_hpp
#define Kros_Utils_Geometry_Ray_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec_mat_operations.hpp>

#include "Vec.hpp"
#include "Pose.hpp"

namespace Kros::Utils::Geometry
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief Represents a ray, which has a start position and a direction.

		This uses the right-hand convention where positive X is rightwards, positive Y is upwards, and positive Z is backwards.
	*/
	class Ray
	{
		public:
			//! \brief Construct a ray at the center of the parent space pointing forward.
			Ray();

			//! \brief Construct a ray at the center of the parent space with specified direction.
			Ray(boost::qvm::vec<double, 3> direction);
			Ray(const boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> &start, const boost::qvm::vec<double, 3> &direction);

			//! \brief Get this ray in a new space given the pose of the parent space relative to the new space.
			Ray Transformed(const Pose &pose) const;

			//! \brief Get this ray in a new space given the pose of the new space relative to the parent space.
			Ray RelativeTo(const Pose &pose) const;

			const boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> &GetStart() const;
			const boost::qvm::vec<double, 3> &GetDirection() const;

			/*!
				\brief Get the point along the ray at length from the start point towards the direction of the ray.

				\returns The start point with an offset of length along the direction.
			*/
			boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> GetPointAtLength(boost::units::quantity<boost::units::si::length> length) const;
		private:
			boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> mStart;
			boost::qvm::vec<double, 3> mDirection;
	};

	inline Ray::Ray() :
		mStart(boost::qvm::zero_vec<boost::units::quantity<boost::units::si::length>, 3>()),
		mDirection({ 0.0, 0.0, -1.0 })
	{
	}

	inline Ray::Ray(boost::qvm::vec<double, 3> direction) :
		mStart(boost::qvm::zero_vec<boost::units::quantity<boost::units::si::length>, 3>()),
		mDirection(normalized(direction))
	{
	}

	inline Ray::Ray(const boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> &start, const boost::qvm::vec<double, 3> &direction) :
		mStart(start),
		mDirection(normalized(direction))
	{
	}

	inline Ray Ray::Transformed(const Pose &pose) const
	{
		return
			Ray
			(
				pose.Position + pose.Orientation * mStart,
				pose.Orientation * mDirection
			);
	}

	inline Ray Ray::RelativeTo(const Pose &pose) const
	{
		return
			Ray
			(
				boost::qvm::inverse(pose.Orientation) * (mStart - pose.Position),
				boost::qvm::inverse(pose.Orientation) * mDirection
			);
	}

	inline const boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> &Ray::GetStart() const
	{
		return mStart;
	}

	inline const boost::qvm::vec<double, 3> &Ray::GetDirection() const
	{
		return mDirection;
	}

	inline boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> Ray::GetPointAtLength
	(
		boost::units::quantity<boost::units::si::length> length
	) const
	{
		return mStart + mDirection * length;
	}

	inline Ray operator*(const boost::qvm::mat<double, 4, 4> &left, const Ray &right)
	{
		return
			Ray
			(
				boost::qvm::vec<double, 3>
				(boost::qvm::XYZ(left * boost::qvm::XYZ1(right.GetStart() / boost::units::si::meters)))
					* boost::units::si::meters,
				boost::qvm::XYZ(left * boost::qvm::XYZ0(right.GetDirection()))
			);
	}

	inline Ray operator*(const boost::qvm::quat<double> &left, const Ray &right)
	{
		return Ray(left * right.GetStart(), left * right.GetDirection());
	}
}

#endif
