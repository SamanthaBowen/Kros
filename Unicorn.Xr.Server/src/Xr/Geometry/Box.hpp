#ifndef Unicorn_Xr_Geometry_Box_hpp
#define Unicorn_Xr_Geometry_Box_hpp

#include <boost/qvm/vec.hpp>

#include "../Pose.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Geometry
{
	struct Box
	{
		Xr::Pose Pose;
		boost::qvm::vec<double, 3> Size;

		Box() :
			Box(Xr::Pose(), boost::qvm::zero_vec<double, 3>())
		{
		}

		Box(const Xr::Pose &pose, const boost::qvm::vec<double, 3> &size) :
			Pose(std::move(pose)),
			Size(std::move(size))
		{
		}

		Box(Xr::Pose &&pose, double width, double height, double depth) :
			Box(pose, boost::qvm::vec<double, 3>({{width, height, depth}}))
		{
		}

		bool Contains(const boost::qvm::vec<double, 3> &point) const;
		// TODO: bool Intersects(const Box &otherBox) const;
	};
}
}
}

#endif
