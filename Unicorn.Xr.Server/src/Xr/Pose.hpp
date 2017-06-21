#ifndef Unicorn_Xr_Pose_hpp
#define Unicorn_Xr_Pose_hpp

#include <boost/qvm/mat.hpp>
#include <boost/qvm/mat_operations.hpp>
#include <boost/qvm/map_mat_vec.hpp>
#include <boost/qvm/map_vec_mat.hpp>
#include <boost/qvm/quat.hpp>
#include <boost/qvm/quat_access.hpp>
#include <boost/qvm/quat_operations.hpp>
#include <boost/qvm/quat_vec_operations.hpp>
#include <boost/qvm/swizzle.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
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

			explicit Pose(const boost::qvm::vec<double, 3> &position) :
				Pose(position, boost::qvm::identity_quat<double>())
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

			boost::qvm::mat<double, 4, 4> GetSelfToParentTransformationMatrix() const
			{
				//Eigen::Matrix4d m;

				//m.col(0) = Eigen::Vector4d(Orientation * Eigen::Vector3d::UnitX(), 0);
				//m.col(1) = Eigen::Vector4d(Orientation * Eigen::Vector3d::UnitY(), 0);
				//m.col(2) = Eigen::Vector4d(Orientation * Eigen::Vector3d::UnitZ(), 0);
				//m.col(3) = Eigen::Vector4d(Position, 1);

				//return m;

				boost::qvm::mat<double, 4, 4> m;

				XYZ(boost::qvm::col<0>(m)) = Orientation * boost::qvm::vec<double, 3>({{1, 0, 0}});
				XYZ(boost::qvm::col<1>(m)) = Orientation * boost::qvm::vec<double, 3>({{0, 1, 0}});
				XYZ(boost::qvm::col<2>(m)) = Orientation * boost::qvm::vec<double, 3>({{0, 0, 1}});
				XYZ(boost::qvm::col<3>(m)) = Position;

				boost::qvm::row<3>(m) = boost::qvm::vec<double, 4>({{0, 0, 0, 1}});

				return m;
			}

			boost::qvm::mat<double, 4, 4> GetParentToSelfTransformationMatrix() const
			{
				return boost::qvm::inverse(GetSelfToParentTransformationMatrix());
			}

			inline Pose RelativeTo(const Pose &origin) const
			{
				return
					Pose
					(
						boost::qvm::inverse(origin.Orientation) * (Position - origin.Position),
						boost::qvm::inverse(origin.Orientation) * Orientation
					);
			}
	};

	inline Pose operator*(const Pose &left, const Pose &right)
	{
		return
			Pose
			(
				left.Position + (left.Orientation * right.Position),
				left.Orientation * right.Orientation
			);
	}

	inline Pose operator*(const boost::qvm::quat<double> &left, const Pose &right)
	{
		return
			Pose
			(
				left * right.Position,
				left * right.Orientation
			);
	}

	inline std::string to_string(const Pose &pose)
	{
		return
			std::string("[(") +
			std::to_string(boost::qvm::X(pose.Position)) + ", " +
			std::to_string(boost::qvm::Y(pose.Position)) + ", " +
			std::to_string(boost::qvm::Z(pose.Position)) + "), (" +
			std::to_string(boost::qvm::S(pose.Orientation)) + ", " +
			std::to_string(boost::qvm::X(pose.Orientation)) + ", " +
			std::to_string(boost::qvm::Y(pose.Orientation)) + ", " +
			std::to_string(boost::qvm::Z(pose.Orientation)) + ")]";
	}
}
}

#endif
