#ifndef Unicorn_Xr_Pose_hpp
#define Unicorn_Xr_Pose_hpp

#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_operations.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_operations.hpp>

namespace Unicorn
{
namespace Xr
{
	struct Pose
	{
		public:
			Pose() :
				Pose(boost::qvm::zero_vec<double, 3>(), boost::qvm::identity_quat<double>())
			{
			}

			Pose(const boost::qvm::vec<double, 3> &position, const boost::qvm::quat<double> &orientation) :
				Position(position),
				Orientation(orientation)
			{
			}

			Pose(double x, double y, double z) :
				Pose({{x, y, z}}, boost::qvm::identity_quat<double>())
			{
			}

			Pose(double x, double y, double z, const boost::qvm::quat<double> &orientation) :
				Pose({{x, y, z}}, orientation)
			{
			}

			boost::qvm::vec<double, 3> Position;
			boost::qvm::quat<double> Orientation;
	};
}
}

#endif
