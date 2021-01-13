#ifndef Kros_Sdk_Simulator_Viewers_Openvr_Convert_hpp
#define Kros_Sdk_Simulator_Viewers_Openvr_Convert_hpp

#ifdef KROS_WITH_OPENVR

#include <boost/qvm/mat_operations.hpp>
#include <openvr.h>
#include <OgreMatrix4.h>

#include <Kros/XrUi/Pose.hpp>

#include "Kros/Sdk/Simulator/detail/BoostQvmConvert.hpp"
#include "../detail/OgreConvert.hpp"

namespace Kros::Sdk::Simulator::Viewers::Openvr
{
	using Kros::Sdk::Simulator::detail::ToXrPose;
	using Kros::Sdk::Simulator::Viewers::detail::ToBoostQvm;
	using Kros::Sdk::Simulator::Viewers::detail::ToOgre;
	using Kros::Sdk::Simulator::Viewers::detail::ToXrPose;

	inline Ogre::Affine3 ToOgre(const vr::HmdMatrix34_t &openvr)
	{
		return
			Ogre::Affine3
			(
				openvr.m[0][0], openvr.m[0][1], openvr.m[0][2], openvr.m[0][3],
				openvr.m[1][0], openvr.m[1][1], openvr.m[1][2], openvr.m[1][3],
				openvr.m[2][0], openvr.m[2][1], openvr.m[2][2], openvr.m[2][3]
			);
	}

	inline Ogre::Matrix4 ToOgre(const vr::HmdMatrix44_t &openvr)
	{
		return
			Ogre::Matrix4
			(
				openvr.m[0][0], openvr.m[0][1], openvr.m[0][2], openvr.m[0][3],
				openvr.m[1][0], openvr.m[1][1], openvr.m[1][2], openvr.m[1][3],
				openvr.m[2][0], openvr.m[2][1], openvr.m[2][2], openvr.m[2][3],
				openvr.m[3][0], openvr.m[3][1], openvr.m[3][2], openvr.m[3][3]
			);
	}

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
