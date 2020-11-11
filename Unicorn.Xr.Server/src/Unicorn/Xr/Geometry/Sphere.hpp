#ifndef Unicorn_Xr_Geometry_Sphere_hpp
#define Unicorn_Xr_Geometry_Sphere_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_vec_operations.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_operations.hpp>
#include <boost/qvm/vec_mat_operations.hpp>
#include <boost/qvm/swizzle.hpp>

#include "Unicorn/Xr/Pose.hpp"

#include "Quantities.hpp"

namespace Unicorn::Xr::Geometry
{
	struct Box;

	/*!
		\brief Describes a sphere with a given center and radius in 3D space.
	*/
	struct Sphere
	{
		boost::qvm::vec<Length, 3> Center;
		Length Radius;

		inline Sphere() :
			Center(boost::qvm::zero_vec<Length, 3>()),
			Radius(Length::from_value(0))
		{
		}

		inline Sphere(const boost::qvm::vec<Length, 3> &center, Length radius) :
			Center(center),
			Radius(radius)
		{
		}

		// TODO: Should this function exist?
		boost::qvm::vec<double, 3> GetCenterInMeters() const;

		Sphere RelativeTo(const Pose &pose) const;
		bool Intersects(const Box &box) const;
	};

	inline boost::qvm::vec<double, 3> Sphere::GetCenterInMeters() const
	{
		return Center / boost::units::si::meters;
	}
}

#include "Box.hpp"

namespace Unicorn::Xr::Geometry
{
	inline Sphere Sphere::RelativeTo(const Pose &pose) const
	{
		return Unicorn::Xr::Geometry::Sphere(inverse(pose.Orientation) * (Center - pose.Position), Radius);
	}

	inline bool Sphere::Intersects(const Box &box) const
	{
		return box.Intersects(*this);
	}
}

#endif
