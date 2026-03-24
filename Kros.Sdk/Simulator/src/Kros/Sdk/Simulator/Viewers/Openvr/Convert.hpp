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

#ifndef Kros_Sdk_Simulator_Viewers_Openvr_Convert_hpp
#define Kros_Sdk_Simulator_Viewers_Openvr_Convert_hpp

#ifdef KROS_WITH_OPENVR

#include <boost/qvm/mat_operations.hpp>
#include <openvr.h>

#include <Kros/XrUi/Pose.hpp>

#include "Kros/Sdk/Simulator/detail/BoostQvmConvert.hpp"
#include "../detail/OgreConvert.hpp"

namespace Kros::Sdk::Simulator::Viewers::Openvr
{
	using Kros::Sdk::Simulator::detail::ToXrPose;
	using Kros::Sdk::Simulator::Viewers::detail::ToBoostQvm;
	using Kros::Sdk::Simulator::Viewers::detail::ToOgre;
	using Kros::Sdk::Simulator::Viewers::detail::ToXrPose;

	inline boost::qvm::mat<double, 3, 4> ToBoostQvm(const vr::HmdMatrix34_t &openvr)
	{
		return boost::qvm::mref(openvr.m);
	}

	inline XrUi::Pose ToXrPose(const vr::HmdMatrix34_t &openvr)
	{
		auto pose = ToXrPose(ToBoostQvm(openvr));
		normalize(pose.Orientation);

		return pose;
	}
}

#endif // #ifdef KROS_WITH_OPENVR

#endif
