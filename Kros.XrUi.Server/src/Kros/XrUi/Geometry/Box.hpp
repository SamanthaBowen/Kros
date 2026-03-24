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

#ifndef Kros_XrUi_Geometry_Box_hpp
#define Kros_XrUi_Geometry_Box_hpp

#include <array>
#include <cmath>
#include <optional>

#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>
#include <boost/qvm/swizzle.hpp>

#include <boost/units/cmath.hpp>

#include <Kros/Utils/Geometry/Ray.hpp>

#include "Kros/XrUi/Pose.hpp"

#include "Quantities.hpp"

namespace Kros::XrUi::Geometry
{
	struct Sphere;

	//! \brief Describes a box with a given center and size in 3D space.
	struct Box
	{
		XrUi::Pose Pose;						//!< The center of this box.
		boost::qvm::vec<Length, 3> Size;	//!< The size of this box.

		Box();
		Box(const XrUi::Pose &pose, const boost::qvm::vec<Length, 3> &size);
		Box(const XrUi::Pose &pose, Length width, Length height, Length depth);

		bool operator ==(const Box &rhs) const;
		bool operator !=(const Box &rhs) const;

		Volume GetVolume() const;

		/*!
			\brief Get the array of the positions of each corner.

			The corners are ordered firstly from front to back, secondly from down to up, and thirdly from left to right.
		*/
		std::array<boost::qvm::vec<Length, 3>, 8> GetCorners() const;

		inline bool Contains(const boost::qvm::vec<Length, 3> &point) const
		{
			const boost::qvm::vec<Length, 3> pointAdapted =
				boost::qvm::vec<double, 3>
				(
					boost::qvm::XYZ
					(
						Pose.GetParentToSelfTransformationMatrix() * boost::qvm::XYZ1(point / boost::units::si::meters)
					)
				) * boost::units::si::meters;

			return
				abs(boost::qvm::X(pointAdapted)) <= boost::qvm::X(Size)/2.0 &&
				abs(boost::qvm::Y(pointAdapted)) <= boost::qvm::Y(Size)/2.0 &&
				abs(boost::qvm::Z(pointAdapted)) <= boost::qvm::Z(Size)/2.0;
		}

		//! Get this box, with a Pose relative to the given Pose.
		Box RelativeTo(const XrUi::Pose &pose) const;

		std::optional<Length> Intersects(const Utils::Geometry::Ray& ray) const;

		bool Contains(const Sphere &sphere) const;
		bool Intersects(const Sphere &sphere) const;

		bool Contains(const Box &other) const;

		std::optional<boost::qvm::vec<Length, 3>> Penetrates
		(
			const Box &other,
			const std::optional<boost::qvm::vec<double, 3>> &direction = std::nullopt
		) const;

		boost::qvm::vec<Length, 3> GetContactOffsetFrom
		(
			const Box &other,
			const boost::qvm::vec<double, 3> &direction
		) const;

		boost::qvm::vec<Length, 3> GetContainmentOffsetFrom(const Box &other) const;
	};

	inline Box::Box() :
		Box(XrUi::Pose(), boost::qvm::zero_vec<Length, 3>())
	{
	}

	inline Box::Box(const XrUi::Pose &pose, const boost::qvm::vec<Length, 3> &size) :
		Pose(pose),
		Size(size)
	{
	}

	inline Box::Box(const XrUi::Pose &pose, Length width, Length height, Length depth) :
		Box(pose, boost::qvm::vec<Length, 3>({ width, height, depth }))
	{
	}

	inline bool Box::operator ==(const Box &rhs) const
	{
		return
			Pose == rhs.Pose and
			Size == rhs.Size;
	}

	inline bool Box::operator !=(const Box &rhs) const
	{
		return
			Pose != rhs.Pose or
			Size != rhs.Size;
	}

	inline Box Box::RelativeTo(const XrUi::Pose &pose) const
	{
		return Box(Pose.RelativeTo(pose), Size);
	}
}

#include "detail/BoxSphere.hpp"

namespace Kros::XrUi::Geometry
{
	inline Volume Box::GetVolume() const
	{
		return boost::qvm::X(Size) * boost::qvm::Y(Size) * boost::qvm::Z(Size);
	}

	inline bool Box::Contains(const Sphere &sphere) const
	{
		const auto sphereAdapted = sphere.RelativeTo(Pose);
		auto boxHalfSize = Size/2.0;

		return
			detail::BoxSphereContainmentCheck<0>(boxHalfSize, sphereAdapted) &&
			detail::BoxSphereContainmentCheck<1>(boxHalfSize, sphereAdapted) &&
			detail::BoxSphereContainmentCheck<2>(boxHalfSize, sphereAdapted);
	}

	inline bool Box::Intersects(const Sphere &sphere) const
	{
		const auto sphereAdapted = sphere.RelativeTo(Pose);
		auto boxHalfSize = Size/2.0;

		return
			detail::BoxSphereIntersectionCheck<0>(boxHalfSize, sphereAdapted) and
			detail::BoxSphereIntersectionCheck<1>(boxHalfSize, sphereAdapted) and
			detail::BoxSphereIntersectionCheck<2>(boxHalfSize, sphereAdapted);
	}
}

#endif
