#ifndef Unicorn_Sdk_Simulator_Viewers_detail_OgreConvert_hpp
#define Unicorn_Sdk_Simulator_Viewers_detail_OgreConvert_hpp

#include <OgreMatrix4.h>
#include <Unicorn/Xr/Pose.hpp>

namespace Unicorn::Sdk::Simulator::Viewers::detail
{
	inline Ogre::Vector3 ToOgre(const boost::qvm::vec<Unicorn::Xr::Pose::Length, 3> &v)
	{
		return
			{
				X(v) / boost::units::si::meters,
				Y(v) / boost::units::si::meters,
				Z(v) / boost::units::si::meters
			};
	}
	
	inline Ogre::Quaternion ToOgre(const boost::qvm::quat<double> &q)
	{
		return { S(q), X(q), Y(q), Z(q) };
	}
	
	inline Ogre::Affine3 ToOgreAffine(const Xr::Pose &pose)
	{
		return Ogre::Affine3(ToOgre(pose.Position), ToOgre(pose.Orientation));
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
}

#endif
