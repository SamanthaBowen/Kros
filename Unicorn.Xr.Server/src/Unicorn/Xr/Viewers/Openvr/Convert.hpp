#ifndef Unicorn_Xr_Viewers_Openvr_Convert_hpp
#define Unicorn_Xr_Viewers_Openvr_Convert_hpp

#include <openvr.h>
#include <OgreMatrix4.h>

#include "Unicorn/Xr/Pose.hpp"

namespace Unicorn
{
namespace Xr
{
namespace Viewers
{
namespace Openvr
{
	inline Ogre::Matrix4 ToOgre(const vr::HmdMatrix34_t &openvr)
	{
		return
			Ogre::Matrix4
			(
				openvr.m[0][0], openvr.m[0][1], openvr.m[0][2], openvr.m[0][3],
				openvr.m[1][0], openvr.m[1][1], openvr.m[1][2], openvr.m[1][3],
				openvr.m[2][0], openvr.m[2][1], openvr.m[2][2], openvr.m[2][3],
				0, 0, 0, 1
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

	inline Pose ToXrPose(const Ogre::Matrix4 &ogre)
	{
		auto ogrePosition = ogre.getTrans();
		auto ogreOrientation = ogre.extractQuaternion();

		return
			Pose
			(
				{ogrePosition.x, ogrePosition.y, ogrePosition.z},
				{ogreOrientation.w, ogreOrientation.x, ogreOrientation.y, ogreOrientation.z}
			);
	}

	inline Pose ToXrPose(const vr::HmdMatrix34_t &openvr)
	{
		return ToXrPose(ToOgre(openvr));
	}
}
}
}
}

#endif
