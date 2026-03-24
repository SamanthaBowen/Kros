/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Grab.hpp"

#include <set>

#include "Kros/XrUi/Root.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;

Grab::Grab(Viewer *viewer, Space space) :
	Grab(viewer, move(space), Sphere(), identity_quat<double>())
{
}

Grab::Grab(Viewer *viewer, Space space, const Sphere &sphere, const quat<double> &orientation) :
	Gesture(viewer),
	mSpace(move(space)),
	mInfo(sphere, orientation),
	mTarget(nullptr)
{
}

namespace
{
	bool Contains(Entity *entity, Pose entityPoseRelativeToSpace, const GrabInfo& grabInfo)
	{
		const auto sphere = grabInfo.GetSphere().RelativeTo(entityPoseRelativeToSpace);
		const Box &box = entity->GetGestureBoundingBox();

		return box.Intersects(sphere);
	}
}

void Grab::InjectInto(Root *root)
{
	if (!mTarget)
	{
		if (!TryEnter(root))
			Unmake();
	}
	else if (root != mTarget->GetRoot())
		Unmake();
}

Entity *Grab::GetTarget() const
{
	return mTarget;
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

bool Grab::TryEnter(Entity *entity)
{
	if (const auto relationPose = entity->GetSpace().GetRelationPose(mSpace))
		return TryEnter(entity, *relationPose);
	else
		return false;
}

bool Grab::TryEnter(Entity *entity, Pose entityPoseRelativeToSpace)
{
	const bool contacts = Contains(entity, entityPoseRelativeToSpace, mInfo);

	// Maybe not a hack. It makes since to prioritize small ones.
	// HACK: This was to get around Compartments not getting grabbed when they should be.

	const auto &childrenUnsorted = entity->GetGestureEnterableChildren(contacts);

	multiset<Entity*, EntityVolumeComparer> children
	(
		childrenUnsorted.cbegin(),
		childrenUnsorted.cend()
	);

	for (auto &&child : children)
	{
		if
		(
			child->GetEffectiveIsPresented() and
			TryEnter(child, entityPoseRelativeToSpace.OffsetBy(child->GetPose()))
		)
			return true;
	}

	if (contacts and entity->GetGrabTargetable())
	{
		if (mTarget != entity)
		{
			mTarget = entity;
			mTargetDestroyedConnection = entity->AddDestroyedHandler([this]() { mTarget = nullptr; });
			Target(entity);
		}
		
		return true;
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
