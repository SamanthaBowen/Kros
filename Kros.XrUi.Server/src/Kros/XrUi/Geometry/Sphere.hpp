#ifndef Kros_XrUi_Geometry_Sphere_hpp
#define Kros_XrUi_Geometry_Sphere_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_vec_operations.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_operations.hpp>
#include <boost/qvm/vec_mat_operations.hpp>
#include <boost/qvm/swizzle.hpp>

#include "Kros/XrUi/Pose.hpp"

#include "Quantities.hpp"

namespace Kros::XrUi::Geometry
{
	struct Box;

	//! \brief Describes a sphere with a given center and radius in 3D space.
	struct Sphere
	{
		boost::qvm::vec<Length, 3> Center;
		Length Radius;

		//! \brief Construct with zero center and radius.
		Sphere();

		Sphere(const boost::qvm::vec<Length, 3> &center, Length radius);

		//! Get this sphere, with a center relative to the given Pose.
		Sphere RelativeTo(const Pose &pose) const;

		bool Intersects(const Box &box) const;
	};

	inline Sphere::Sphere() :
		Center(boost::qvm::zero_vec<Length, 3>()),
		Radius(Length::from_value(0))
	{
	}

	inline Sphere::Sphere(const boost::qvm::vec<Length, 3> &center, Length radius) :
		Center(center),
		Radius(radius)
	{
	}
}

#include "Box.hpp"

namespace Kros::XrUi::Geometry
{
	inline Sphere Sphere::RelativeTo(const Pose &pose) const
	{
		return Kros::XrUi::Geometry::Sphere(inverse(pose.Orientation) * (Center - pose.Position), Radius);
	}

	inline bool Sphere::Intersects(const Box &box) const
	{
		return box.Intersects(*this);
	}
}

#endif
