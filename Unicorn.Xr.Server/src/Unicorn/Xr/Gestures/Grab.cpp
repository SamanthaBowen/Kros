#include "Grab.hpp"

#include <set>

#include "Unicorn/Xr/Root.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Grab::Grab(Viewer *viewer, Space space) :
	Grab(viewer, move(space), Sphere(), identity_quat<double>())
{
}

Grab::Grab(Viewer *viewer, Space space, const Sphere &sphere, const quat<double> &orientation) :
	Gesture(viewer),
	mSpace(move(space)),
	mInfo(sphere, orientation),
	mGrabbedEntity(nullptr)
{
}

namespace
{
	bool Contains(Entity *entity, const Grab &grab)
	{
		if (const auto sphere = grab.GetSphereRelativeTo(entity->GetSpace()))
		{
			const Box &box = entity->GetGestureBoundingBox();

			return box.Intersects(*sphere);
		}
		else
			return false;
	}
}

void Grab::InjectInto(Root *root)
{
	if (!mGrabbedEntity)
	{
		if (!PropagateImpl(root))
			Unmake();
	}
	else if (root != mGrabbedEntity->GetRoot())
		Unmake();
}

Entity *Grab::GetTarget() const
{
	return mGrabbedEntity;
}

optional<GrabInfo> Grab::GetInfoRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return mInfo.RelativeTo(*relationPose);
	else
		return nullopt;
}

optional<Sphere> Grab::GetSphereRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return mInfo.GetSphere().RelativeTo(*relationPose);
	else
		return nullopt;
}

optional<Pose> Grab::GetPoseRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return mInfo.GetPose().RelativeTo(*relationPose);
	else
		return nullopt;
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
	if (Contains(entity, *this))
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

AbsoluteGrab::AbsoluteGrab(Viewer *viewer, Space space) :
	Grab(viewer, space)
{
}

AbsoluteGrab::AbsoluteGrab(Viewer *viewer, Space space, const Sphere &sphere, const quat<double> &orientation) :
	Grab(viewer, space, sphere, orientation)
{
}

AbsoluteGrab::AbsoluteGrab(Viewer *viewer, Space space, const Pose &pose, Length radius) :
	AbsoluteGrab(viewer, space, Sphere(pose.Position, radius), pose.Orientation)
{
}

AbsoluteGrab::AbsoluteGrab(Viewer *viewer, Space space, Length radius) :
	AbsoluteGrab(viewer, space, Pose(), radius)
{
}

void AbsoluteGrab::SetInfo(const GrabInfo &info)
{
	const auto &oldInfo = exchange(mInfo, info);

	mUpdated();
	mInfoChanged(oldInfo, mInfo);
}

void AbsoluteGrab::SetSphere(const Sphere &sphere)
{
	SetInfo(GrabInfo(sphere, mInfo.GetOrientation()));
}

void AbsoluteGrab::SetOrientation(const quat<double> &orientation)
{
	SetInfo(GrabInfo(mInfo.GetSphere(), orientation));
}

void AbsoluteGrab::SetPose(const Pose &pose)
{
	SetInfo(GrabInfo(pose, mInfo.GetRadius()));
}

void AbsoluteGrab::SetRadius(Length radius)
{
	SetInfo(GrabInfo(mInfo.GetPose(), radius));
}
