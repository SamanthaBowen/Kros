#ifndef Unicorn_Xr_Geometry_Ray_hpp
#define Unicorn_Xr_Geometry_Ray_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>

#include <boost/optional.hpp>

#include "Box.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Geometry
{
	struct Ray
	{
		boost::qvm::vec<double, 3> Start;
		boost::qvm::vec<double, 3> Direction;

		Ray() :
			Start(boost::qvm::zero_vec<double, 3>()),
			Direction(boost::qvm::zero_vec<double, 3>())
		{
		}

		Ray(boost::qvm::vec<double, 3> &&start, boost::qvm::vec<double, 3> &&direction) :
			Start(std::move(start)),
			Direction(std::move(direction))
		{
		}

		boost::optional<double> Intersects(const Box &box) const;
	};

	inline Ray operator*(const boost::qvm::mat<double, 4, 4> &left, const Ray &right)
	{
		boost::qvm::vec<double, 4> start;
		boost::qvm::vec<double, 4> direction;

		boost::qvm::XYZ(start) = right.Start;
		boost::qvm::W(start) = 1;

		boost::qvm::XYZ(direction) = right.Direction;
		boost::qvm::W(direction) = 0;

		return Ray(boost::qvm::XYZ(left * start), boost::qvm::XYZ(left * direction));
	}

	inline Ray operator*(const boost::qvm::quat<double> &left, const Ray &right)
	{
		return Ray(left * right.Start, left * right.Direction);
	}
}
}
}

#endif
