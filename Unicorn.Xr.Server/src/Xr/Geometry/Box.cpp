#include <boost/qvm/mat.hpp>
#include <boost/qvm/vec.hpp>
#include <boost/qvm/vec_access.hpp>
#include <boost/qvm/vec_mat_operations.hpp>
#include <boost/qvm/swizzle.hpp>

#include <OgreAxisAlignedBox.h>
#include <OgreSphere.h>

#include "Box.hpp"
#include "Sphere.hpp"

using namespace boost::qvm;
using namespace Unicorn::Xr::Geometry;

bool Box::Intersects(const Sphere &sphere) const
{
	Sphere sphereAdapted = Sphere::MutliplyToSphere(Pose.GetParentToSelfTransformationMatrix(), sphere);

	Ogre::AxisAlignedBox oBox =
		Ogre::AxisAlignedBox
		(
			Ogre::Vector3(-X(Size)/2, -Y(Size)/2, -Z(Size)/2),
			Ogre::Vector3(X(Size)/2, Y(Size)/2, Z(Size)/2)
		);

	Ogre::Sphere oSphere =
		Ogre::Sphere
		(
			Ogre::Vector3(X(sphereAdapted.Center), Y(sphereAdapted.Center), Z(sphereAdapted.Center)),
			sphereAdapted.Radius
		);

	return oBox.intersects(oSphere);
}
