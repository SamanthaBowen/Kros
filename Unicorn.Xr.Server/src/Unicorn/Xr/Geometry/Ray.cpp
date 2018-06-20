#include "Ray.hpp"

#include <OgreRay.h>
#include <OgreAxisAlignedBox.h>

using namespace std;
using namespace boost;

using namespace Unicorn::Xr::Geometry;

optional<double> Ray::Intersects(const Box &box) const
{
	Ray ray = box.Pose.GetParentToSelfTransformationMatrix() * *this;

	// TODO: Don't rely on OGRE for intersection check.

	Ogre::Ray oRay =
		Ogre::Ray
		(
			Ogre::Vector3(X(ray.Start), Y(ray.Start), Z(ray.Start)),
			Ogre::Vector3(X(ray.Direction), Y(ray.Direction), Z(ray.Direction))
		);

	// Because one small floating point error can cause a negative size.
	auto size = box.Size;
	X(size) = max(X(size), 0.0);
	Y(size) = max(Y(size), 0.0);
	Z(size) = max(Z(size), 0.0);

	Ogre::AxisAlignedBox oBox =
		Ogre::AxisAlignedBox
		(
			Ogre::Vector3(-X(size)/2, -Y(size)/2, -Z(size)/2),
			Ogre::Vector3(X(size)/2, Y(size)/2, Z(size)/2)
		);

	auto pair = oRay.intersects(oBox);

	if (pair.first)
		return pair.second;
	else
		return none;
}
