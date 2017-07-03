#include "Ray.hpp"

#include <OgreRay.h>
#include <OgreAxisAlignedBox.h>

using namespace boost;

using namespace Unicorn::Xr::Geometry;

optional<double> Ray::Intersects(const Box &box) const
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

	auto pair = oRay.intersects(oBox);

	if (pair.first)
		return pair.second;
	else
		return none;
}
