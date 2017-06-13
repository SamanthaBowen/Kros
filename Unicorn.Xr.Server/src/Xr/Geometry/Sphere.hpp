#ifndef Unicorn_Xr_Geometry_Sphere_hpp
#define Unicorn_Xr_Geometry_Sphere_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_operations.hpp>
#include <boost/qvm/vec_mat_operations.hpp>
#include <boost/qvm/swizzle.hpp>

#include "../Pose.hpp"

namespace Unicorn
{
	namespace Xr
	{
		namespace Geometry
		{
			struct Box;

			struct Sphere
			{
				inline static Sphere MutliplyToSphere(const boost::qvm::mat<double, 4, 4> &left, const Sphere &right)
				{
					boost::qvm::vec<double, 4> center;
					boost::qvm::vec<double, 4> radius;

					boost::qvm::XYZ(center) = right.Center;
					boost::qvm::W(center) = 1;

					boost::qvm::X(radius) = right.Radius;
					boost::qvm::YZW(radius) = boost::qvm::vec<double, 3>({{0, 0, 0}});

					return Sphere(boost::qvm::XYZ(left * center), boost::qvm::mag(boost::qvm::XYZ(left * radius)));
				}

				boost::qvm::vec<double, 3> Center;
				double Radius;

				Sphere(const boost::qvm::vec<double, 3> &center, double radius) :
					Center(center),
					Radius(radius)
				{
				}

				bool Intersects(const Box &box) const;
			};
		}
	}
}

#include "Box.hpp"

inline bool Unicorn::Xr::Geometry::Sphere::Intersects(const Unicorn::Xr::Geometry::Box &box) const
{
	return box.Intersects(*this);
}

#endif
