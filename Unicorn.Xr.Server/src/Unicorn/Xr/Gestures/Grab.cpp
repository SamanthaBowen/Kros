#include "Grab.hpp"

#include <set>

#include "Unicorn/Xr/Root.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Grab::Grab(Viewer *viewer) :
	Grab(viewer, Sphere(), identity_quat<double>())
{
}

Grab::Grab(Viewer *viewer, const Sphere &sphere, const quat<double> &orientation) :
	Gesture(viewer),
	mSphere(sphere),
	mOrientation(orientation),
	mGrabbedEntity(nullptr)
{
}

namespace
{
	bool Contains(Entity *entity, const Sphere &sphere)
	{
		const Box &box = entity->GetGestureBoundingBox();
		const Sphere &sphereLocal = sphere.RelativeTo(entity->GetAbsolutePose());

		return box.Intersects(sphereLocal);
	}
}

void Grab::InjectInto(Root *root)
{
	if (!mGrabbedEntity)
	{
		if (!PropagateImpl(root))
			Unmake();
	}
}

Entity *Grab::GetTarget() const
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

Length Grab::GetRadius() const
{
	return mSphere.Radius;
}

namespace
{
	struct EntityVolumeComparer
	{
		bool operator()(Entity *a, Entity *b) const
		{
			return a->GetGestureBoundingBox().GetVolume() < b->GetGestureBoundingBox().GetVolume();
			//return std::less<Volume>()(a->GetGestureBoundingBox().GetVolume(), b->GetGestureBoundingBox().GetVolume());
		}
	};
}

#include <iostream>

bool Grab::PropagateImpl(Entity *entity)
{
	if (Contains(entity, mSphere))
	{
		// Maybe not a hack. It makes since to prioritize small ones.
		// HACK: This was to get around Compartments not getting grabbed when they should be.

		const auto &childrenUnsorted = entity->GetChildren();

		multiset<Entity*, EntityVolumeComparer> children
		(
			childrenUnsorted.cbegin(),
			childrenUnsorted.cend()
		);

		for (auto &&child : children)
		{
			if (PropagateImpl(child))
				return true;
		}

		if (entity->GetGrabTargetable())
		{
			if (mGrabbedEntity != entity)
			{
				mGrabbedEntity = entity;
				mGrabbedEntityDestroyedConnection = entity->AddDestroyedHandler([this]() { mGrabbedEntity = nullptr; });
				Target(entity);
			}
			
			return true;
		}
		else
			return false;
	}
	else
		return false;
}

AbsoluteGrab::AbsoluteGrab(Viewer *viewer) :
	Grab(viewer)
{
}

AbsoluteGrab::AbsoluteGrab(Viewer *viewer, const Sphere &sphere, const quat<double> &orientation) :
	Grab(viewer, sphere, orientation)
{
}

AbsoluteGrab::AbsoluteGrab(Viewer *viewer, const Pose &pose, Length radius) :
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
