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
