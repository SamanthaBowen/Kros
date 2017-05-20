#include <OgreRay.h>
#include <OgreAxisAlignedBox.h>

#include "Ray.hpp"

using namespace Unicorn::Xr::Geometry;

std::pair<bool, double> Ray::Intersects(const Box &box)
{
	Ray ray = box.Pose.GetParentToSelfTransformationMatrix() * *this;

	Ogre::Ray oRay =
		Ogre::Ray
		(
			Ogre::Vector3(X(ray.Start), Y(ray.Start), Z(ray.Start)),
			Ogre::Vector3(X(ray.Direction), Y(ray.Direction), Z(ray.Direction))
		);

	Ogre::AxisAlignedBox oBox =
		Ogre::AxisAlignedBox
		(
			Ogre::Vector3(-X(box.Size)/2, -Y(box.Size)/2, -Z(box.Size)/2),
			Ogre::Vector3(X(box.Size)/2, Y(box.Size)/2, Z(box.Size)/2)
		);

	return oRay.intersects(oBox);
}
