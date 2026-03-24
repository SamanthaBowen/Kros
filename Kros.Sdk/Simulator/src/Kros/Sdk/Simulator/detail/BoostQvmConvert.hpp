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

#ifndef Kros_Sdk_Simulator_detail_BoostQvmConvert_hpp
#define Kros_Sdk_Simulator_detail_BoostQvmConvert_hpp

#include <boost/qvm/map_mat_mat.hpp>
#include <boost/qvm/mat_operations.hpp>

namespace Kros::Sdk::Simulator::detail
{
	inline boost::qvm::mat<double, 3, 4> homogeneous_inverse(const boost::qvm::mat<double, 3, 4> &m)
	{
		boost::qvm::mat<double, 4, 4> m4;
		boost::qvm::del_row<3>(m4) = m;
		boost::qvm::row<3>(m4) = boost::qvm::vec<double, 4> { 0.0, 0.0, 0.0, 1.0 };

		return boost::qvm::del_row<3>(inverse(m4));
	}

	inline XrUi::Pose ToXrPose(const boost::qvm::mat<double, 3, 4> &boostQvm)
	{
		const auto position = boost::qvm::vec<double, 3>(boost::qvm::col<3>(boostQvm)) * boost::units::si::meters;
		const auto orientation = boost::qvm::convert_to<boost::qvm::quat<double>>(boost::qvm::del_col<3>(boostQvm));

		return XrUi::Pose(position, orientation);
	}
}

#endif
