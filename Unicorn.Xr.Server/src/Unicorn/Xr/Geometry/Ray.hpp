#ifndef Unicorn_Xr_Geometry_Ray_hpp
#define Unicorn_Xr_Geometry_Ray_hpp

#include <optional>

#include <boost/qvm/mat.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>

#include "Quantities.hpp"
#include "Box.hpp"

namespace Unicorn::Xr::Geometry
{
	struct Ray
	{
		boost::qvm::vec<Length, 3> Start;
		boost::qvm::vec<double, 3> Direction;

		Ray() :
			Start(boost::qvm::zero_vec<Length, 3>()),
			Direction(boost::qvm::zero_vec<double, 3>())
		{
		}

		Ray(boost::qvm::vec<Length, 3> &&start, boost::qvm::vec<double, 3> &&direction) :
			Start(std::move(start)),
			Direction(std::move(direction))
		{
		}

		std::optional<double> Intersects(const Box &box) const;
	};

	inline Ray operator*(const boost::qvm::mat<double, 4, 4> &left, const Ray &right)
	{
		return
			Ray
			(
				boost::qvm::vec<double, 3>
				(boost::qvm::XYZ(left * boost::qvm::XYZ1(right.Start / boost::units::si::meters)))
					* boost::units::si::meters,
				boost::qvm::XYZ(left * boost::qvm::XYZ0(right.Direction))
			);
	}

	inline Ray operator*(const boost::qvm::quat<double> &left, const Ray &right)
	{
		return Ray(left * right.Start, left * right.Direction);
	}
}

#endif
