#include "Ray.hpp"

#include <OgreRay.h>
#include <OgreAxisAlignedBox.h>

using namespace std;
using namespace boost;
using namespace boost::units;

using namespace Unicorn::Xr::Geometry;

optional<double> Ray::Intersects(const Box &box) const
{
	Ray ray = box.Pose.GetParentToSelfTransformationMatrix() * *this;

	// TODO: Don't rely on OGRE for intersection check.

	const auto rayStart = ray.Start / si::meters;

	Ogre::Ray oRay =
		Ogre::Ray
		(
			Ogre::Vector3(X(rayStart), Y(rayStart), Z(rayStart)),
			Ogre::Vector3(X(ray.Direction), Y(ray.Direction), Z(ray.Direction))
		);

	// Because one small floating point error can cause a negative size.
	boost::qvm::vec<double, 3> size = box.Size / si::meters;
	X(size) = max(0.0, X(size));
	Y(size) = max(0.0, Y(size));
	Z(size) = max(0.0, Z(size));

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
		return nullopt;
}
