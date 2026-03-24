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

#ifndef Kros_Utils_Geometry_Plane_hpp
#define Kros_Utils_Geometry_Plane_hpp

#include <optional>
#include <boost/qvm/vec_operations.hpp>
#include <boost/units/quantity.hpp>
#include <boost/units/systems/si/length.hpp>

#include "Vec.hpp"
#include "Ray.hpp"

namespace Kros::Utils::Geometry
{
	/*!
		\ingroup Kros_Cpp_Utils
		\brief Represents a plane.

		This uses the right-hand convention where positive X is rightwards, positive Y is upwards, and positive Z is backwards.
	*/
	class Plane
	{
		public:
			//! \brief Construct the XY plane at the center of the parent space.
			Plane();

			//! \brief Construct a plane using a point and normal.
			Plane
			(
				boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> point,
				boost::qvm::vec<double, 3> normal
			);

			//! \brief Construct a plane using a point and two vectors on the plane.
			Plane
			(
				boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> point,
				boost::qvm::vec<double, 3> v0, boost::qvm::vec<double, 3> v1
			);

			bool operator ==(const Plane &rhs) const;
			bool operator !=(const Plane &rhs) const;

			boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> GetPoint() const;
			boost::qvm::vec<double, 3> GetNormal() const;

			// TODO: variant<nullopt, ray, point> GetIntersection
			std::optional<boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3>>
			GetIntersectionPoint(Ray ray) const;
		private:
			boost::qvm::vec<double, 3> mDirection;
			boost::units::quantity<boost::units::si::length> mDistance;
	};

	inline Plane::Plane
	(
		boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> point,
		boost::qvm::vec<double, 3> normal
	) :
		mDirection(normalized(normal)),
		mDistance(dot(mDirection, point))
	{
		if (mDistance < boost::units::quantity<boost::units::si::length>::from_value(0))
		{
			mDirection = -mDirection;
			mDistance = -mDistance;
		}
	}

	inline Plane::Plane
	(
		boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> point,
		boost::qvm::vec<double, 3> v0, boost::qvm::vec<double, 3> v1
	) :
		Plane(point, cross(v0, v1))
	{
	}

	inline bool Plane::operator ==(const Plane &rhs) const
	{
		return
			(
				mDirection == rhs.mDirection and
				mDistance == rhs.mDistance
			)
			or
			(
				mDirection == -rhs.mDirection and
				mDistance == -rhs.mDistance
			);
	}

	inline bool Plane::operator !=(const Plane &rhs) const
	{
		return !(*this == rhs);
	}

	inline boost::qvm::vec<boost::units::quantity<boost::units::si::length>, 3> Plane::GetPoint() const
	{
		return mDistance * mDirection;
	}

	inline boost::qvm::vec<double, 3> Plane::GetNormal() const
	{
		return mDirection;
	}
}

#endif
