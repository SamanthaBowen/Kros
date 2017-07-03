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

namespace Unicorn
{
	namespace Xr
	{
		namespace Geometry
		{
			struct Box;

			struct Sphere
			{
				boost::qvm::vec<double, 3> Center;
				double Radius;

				inline Sphere() :
					Radius(0.0)
				{
				}

				inline Sphere(const boost::qvm::vec<double, 3> &center, double radius) :
					Center(center),
					Radius(radius)
				{
				}

				Sphere RelativeTo(const Pose &pose) const;
				bool Intersects(const Box &box) const;
			};
		}
	}
}

#include "Box.hpp"

inline Unicorn::Xr::Geometry::Sphere Unicorn::Xr::Geometry::Sphere::RelativeTo(const Unicorn::Xr::Pose &pose) const
{
	return Unicorn::Xr::Geometry::Sphere(inverse(pose.Orientation) * (Center - pose.Position), Radius);
}

inline bool Unicorn::Xr::Geometry::Sphere::Intersects(const Unicorn::Xr::Geometry::Box &box) const
{
	return box.Intersects(*this);
}

#endif
