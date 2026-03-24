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

#ifndef Kros_XrUi_Geometry_Plane_hpp
#define Kros_XrUi_Geometry_Plane_hpp

#include <optional>

#include <boost/qvm/mat.hpp>
#include <boost/qvm/map_mat_mat.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>

#include <Kros/Utils/Geometry/Ray.hpp>

#include "Quantities.hpp"
#include "Box.hpp"

namespace Kros::XrUi::Geometry
{
	class Plane;

	Plane operator*(const boost::qvm::mat<double, 4, 4> &lhs, const Plane &rhs);

	//! \brief Describes a one-sided plane with a normal direction and a shortest distance from the origin.
	class Plane
	{
		friend Plane Geometry::operator*(const boost::qvm::mat<double, 4, 4> &lhs, const Plane &rhs);

		public:
			Plane(const boost::qvm::vec<double, 4> &equation);
			Plane(const boost::qvm::vec<double, 3> &normal, Length distance);

			//! \brief Get the a, b, c, and d values of the plane equation ax + by + cz = d as a vector.
			const boost::qvm::vec<double, 4> &GetEquation() const;

			boost::qvm::vec<double, 3> GetNormal() const;
			Length GetDistance() const;

			std::optional<Length> Intersects(const Utils::Geometry::Ray& ray) const;
		private:
			boost::qvm::vec<double, 4> mEquation;
	};

	inline Plane::Plane(const boost::qvm::vec<double, 4> &equation) :
		mEquation(equation)
	{
	}

	inline Plane::Plane(const boost::qvm::vec<double, 3> &normal, Length distance)
	{
		XYZ(mEquation) = normalized(normal);
		W(mEquation) = -distance.value();
	}

	inline Plane operator*(const boost::qvm::mat<double, 4, 4>& lhs, const Plane &rhs)
	{
		return Plane(transposed(inverse(lhs))*rhs.mEquation);
	}

	inline const boost::qvm::vec<double, 4> &Plane::GetEquation() const
	{
		return mEquation;
	}

	inline boost::qvm::vec<double, 3> Plane::GetNormal() const
	{
		return XYZ(mEquation);
	}

	inline Length Plane::GetDistance() const
	{
		return -W(mEquation) * boost::units::si::meters;
	}
}

#endif
