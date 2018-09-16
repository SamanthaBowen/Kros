#ifndef Unicorn_Sdk_Simulator_Viewers_Openvr_Convert_hpp
#define Unicorn_Sdk_Simulator_Viewers_Openvr_Convert_hpp

#include <openvr.h>
#include <OgreMatrix4.h>

#include <Unicorn/Xr/Pose.hpp>

namespace Unicorn::Sdk::Simulator::Viewers::Openvr
{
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

	inline Xr::Pose ToXrPose(const Ogre::Vector3 &position, const Ogre::Quaternion &orientation)
	{
		auto pose =
			Xr::Pose
			(
				{
					position.x * boost::units::si::meters,
					position.y * boost::units::si::meters,
					position.z * boost::units::si::meters
				},
				{ orientation.w, orientation.x, orientation.y, orientation.z }
			);

		normalize(pose.Orientation);

		return pose;
	}

	inline Xr::Pose ToXrPose(const Ogre::Affine3 &ogre)
	{
		return ToXrPose(ogre.getTrans(), ogre.extractQuaternion());
	}

	inline Xr::Pose ToXrPose(const Ogre::Matrix4 &ogre)
	{
		return ToXrPose(ogre.getTrans(), ogre.extractQuaternion());
	}

	inline Xr::Pose ToXrPose(const vr::HmdMatrix34_t &openvr)
	{
		return ToXrPose(ToOgre(openvr));
	}
}

#endif
