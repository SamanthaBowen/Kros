#include "Grab.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Grab::Grab(const Sphere &sphere, const quat<double> &orientation) :
	mSphere(sphere),
	mOrientation(orientation),
	mGrabbedEntity(nullptr)
{
}

static bool Contains(shared_ptr<Entity> entity, const Sphere &sphere)
{
	const Box &box = entity->GetGestureBoundingBox();
	const Sphere &sphereLocal = Sphere::MutliplyToSphere(inverse(entity->GetSelfToWorldTransformationMatrix()), sphere);

	return box.Contains(sphereLocal);
}

void Grab::Propogate(shared_ptr<Entity> entity)
{
	if (!mGrabbedEntity)
	{
		if (!PropogateImpl(entity))
			Unmake();
	}
}

shared_ptr<Entity> Grab::GetTarget() const
{
	return mGrabbedEntity;
}

Sphere Grab::GetSphere() const
{
	return mSphere;
}

quat<double> Grab::GetOrientation() const
{
	return mOrientation;
}

Pose Grab::GetPose() const
{
	return Pose(mSphere.Center, mOrientation);
}

bool Grab::PropogateImpl(shared_ptr<Entity> entity)
{
	for (auto &&child : entity->GetChildren())
	{
		if (Contains(child, mSphere))
		{
			if (PropogateImpl(child))
				return true;
		}
	}

	if (entity->GetGrabTargetable())
	{
		Target(entity);
		mGrabbedEntity = entity;
		return true;
	}
	else
		return false;
}

AbsoluteGrab::AbsoluteGrab(const Sphere &sphere, const quat<double> &orientation) :
	Grab(sphere, orientation)
{
}

void AbsoluteGrab::SetSphere(const Sphere &sphere)
{
	auto &&oldSphere = exchange(mSphere, sphere);

	mUpdated();
}

void AbsoluteGrab::SetOrientation(const quat<double> &orientation)
{
	exchange(mOrientation, orientation);

	mUpdated();
}

void AbsoluteGrab::SetPose(const Pose &pose)
{
	exchange(mSphere.Center, pose.Position);
	exchange(mOrientation, pose.Orientation);

	mUpdated();
}
