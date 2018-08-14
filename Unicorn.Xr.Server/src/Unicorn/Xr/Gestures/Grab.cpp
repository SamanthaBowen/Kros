#include "Grab.hpp"

#include <set>

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Viewers;

Grab::Grab(const shared_ptr<Viewer> &viewer, const Sphere &sphere, const quat<double> &orientation) :
	Gesture(viewer),
	mSphere(sphere),
	mOrientation(orientation),
	mGrabbedEntity(nullptr)
{
}

static bool Contains(shared_ptr<Entity> entity, const Sphere &sphere)
{
	const Box &box = entity->GetGestureBoundingBox();
	const Sphere &sphereLocal = sphere.RelativeTo(entity->GetAbsolutePose());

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

struct EntityVolumeComparer
{
	bool operator()(const shared_ptr<Entity> &a, const shared_ptr<Entity> &b) const
	{
		return a->GetGestureBoundingBox().GetVolume() < b->GetGestureBoundingBox().GetVolume();
		//return std::less<Volume>()(a->GetGestureBoundingBox().GetVolume(), b->GetGestureBoundingBox().GetVolume());
	}
};

bool Grab::PropogateImpl(shared_ptr<Entity> entity)
{
	if (Contains(entity, mSphere))
	{
		// Maybe not a hack. It makes since to prioritize small ones.
		// HACK: This was to get around Compartments not getting grabbed when they should be.

		const auto &childrenUnsorted = entity->GetChildren();

		multiset<shared_ptr<Entity>, EntityVolumeComparer> children
		(
			childrenUnsorted.cbegin(),
			childrenUnsorted.cend()
		);

		for (auto &&child : children)
		{
			if (PropogateImpl(child))
				return true;
		}

		if (entity->GetGrabTargetable())
		{
			mGrabbedEntity = entity;
			Target(entity);
			return true;
		}
		else
			return false;
	}
	else
		return false;
}

AbsoluteGrab::AbsoluteGrab(const shared_ptr<Viewer> &viewer, const Sphere &sphere, const quat<double> &orientation) :
	Grab(viewer, sphere, orientation)
{
}

AbsoluteGrab::AbsoluteGrab(const shared_ptr<Viewer> &viewer, const Pose &pose, Length radius) :
	AbsoluteGrab(viewer, Sphere(pose.Position, radius), pose.Orientation)
{
}

void AbsoluteGrab::SetSphere(const Sphere &sphere)
{
	const auto &oldSphere = exchange(mSphere, sphere);

	mUpdated();
	mPoseChanged(Pose(oldSphere.Center, mOrientation), GetPose());
	mRadiusChanged(oldSphere.Radius, mSphere.Radius);
	mSphereChanged(oldSphere, mSphere);
}

void AbsoluteGrab::SetOrientation(const quat<double> &orientation)
{
	const auto &oldOrientation = exchange(mOrientation, orientation);

	mUpdated();
	mPoseChanged(Pose(mSphere.Center, oldOrientation), GetPose());
}

void AbsoluteGrab::SetPose(const Pose &pose)
{
	const auto oldSphereCenter = exchange(mSphere.Center, pose.Position);
	const auto oldOrientation = exchange(mOrientation, pose.Orientation);

	mUpdated();
	mPoseChanged(Pose(oldSphereCenter, oldOrientation), GetPose());
	mSphereChanged(Sphere(oldSphereCenter, mSphere.Radius), mSphere);
}

void AbsoluteGrab::SetRadius(Length radius)
{
	const auto &oldSphereRadius = exchange(mSphere.Radius, radius);

	mUpdated();
	mRadiusChanged(oldSphereRadius, mSphere.Radius);
	mSphereChanged(Sphere(mSphere.Center, oldSphereRadius), mSphere);
}
