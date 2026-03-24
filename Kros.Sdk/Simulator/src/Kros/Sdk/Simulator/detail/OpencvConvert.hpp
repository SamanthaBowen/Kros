/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#ifndef Kros_Sdk_Simulator_detail_OpencvConvert_hpp
#define Kros_Sdk_Simulator_detail_OpencvConvert_hpp

#include <Kros/XrUi/Pose.hpp>

#include "BoostQvmConvert.hpp"

namespace Kros::Sdk::Simulator::detail
{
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

	inline XrUi::Pose ToXrPose(const cv::Matx31d &translation, const cv::Matx33d &rotation)
	{
		return ToXrPose(ToBoostQvm(translation, rotation));
	}
}

#endif
