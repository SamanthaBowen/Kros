#ifndef Unicorn_Sdk_Simulator_detail_OpencvConvert_hpp
#define Unicorn_Sdk_Simulator_detail_OpencvConvert_hpp

// TODO: Include Ogre Convert instead of Openvr convert.
#include "Unicorn/Sdk/Simulator/Viewers/Openvr/Convert.hpp"

namespace Unicorn::Sdk::Simulator::detail
{
	inline Ogre::Affine3 ToOgre(const cv::Matx31d &translation, const cv::Matx33d &rotation)
	{
		return
			Ogre::Affine3
			(
				rotation(0, 0), rotation(0, 1), rotation(0, 2), translation(0),
				rotation(1, 0), rotation(1, 1), rotation(1, 2), translation(1),
				rotation(2, 0), rotation(2, 1), rotation(2, 2), translation(2)
			);
	}

	inline Ogre::Matrix4 ToOgre(const cv::Matx44d &opencv)
	{
		return
			Ogre::Matrix4
			(
				opencv(0, 0), opencv(0, 1), opencv(0, 2), opencv(0, 3),
				opencv(1, 0), opencv(1, 1), opencv(1, 2), opencv(1, 3),
				opencv(2, 0), opencv(2, 1), opencv(2, 2), opencv(2, 3),
				opencv(3, 0), opencv(3, 1), opencv(3, 2), opencv(3, 3)
			);
	}

	inline boost::qvm::mat<double, 4, 4> ToBoostQvm(const cv::Matx44d &opencv)
	{
		return
			boost::qvm::mat<double, 4, 4>
			{
				opencv(0, 0), opencv(0, 1), opencv(0, 2), opencv(0, 3),
				opencv(1, 0), opencv(1, 1), opencv(1, 2), opencv(1, 3),
				opencv(2, 0), opencv(2, 1), opencv(2, 2), opencv(2, 3),
				opencv(3, 0), opencv(3, 1), opencv(3, 2), opencv(3, 3)
			};
	}

	inline boost::qvm::mat<double, 3, 4> ToBoostQvm(const cv::Matx31d &translation, const cv::Matx33d &rotation)
	{
		return
			boost::qvm::mat<double, 3, 4>
			{
				rotation(0, 0), rotation(0, 1), rotation(0, 2), translation(0),
				rotation(1, 0), rotation(1, 1), rotation(1, 2), translation(1),
				rotation(2, 0), rotation(2, 1), rotation(2, 2), translation(2)
			};
	}

	inline Xr::Pose ToXrPose(const cv::Matx31d &translation, const cv::Matx33d &rotation)
	{
		return ToXrPose(ToBoostQvm(translation, rotation));
	}
}

#endif
