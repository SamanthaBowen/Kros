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

#include "Push.hpp"

#include <limits>
#include <map>
#include <memory>
#include <utility>

#include <boost/optional.hpp>
#include <boost/qvm/mat_operations.hpp>

#include "Kros/XrUi/Entity.hpp"
#include "Kros/XrUi/Root.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;

Push::Push(Viewer *viewer, Space space) :
	Push(viewer, move(space), Box(), { 0, 0, 0 })
{
}

Push::Push(Viewer *viewer, Space space, const Box &box, const vec<double, 3> &direction) :
	Gesture(viewer),
	mSpace(move(space)),
	mInfo(box, direction)
{
}

namespace
{
	bool Intersects(Entity *entity, Pose entityPoseRelativeToSpace, const PushInfo& pushInfo)
	{
		const auto pushBox = pushInfo.GetBox().RelativeTo(entityPoseRelativeToSpace);
		const Box &entityBox = entity->GetGestureBoundingBox();

		// TODO: Can `Penetrates` be replaced with `Intersects`? Maybe Box should have a `Intersects` in addition to `Penetrates`.
		return bool(entityBox.Penetrates(pushBox));
	}
}

void Push::InjectInto(Root *root)
{
	vector<Entity *> entitiesToCheck;
	entitiesToCheck.reserve(mEnteredEntities.size());
	for (const auto &entityConnectionPair : mEnteredEntities)
		entitiesToCheck.push_back(entityConnectionPair.first);

	for (const auto entity : entitiesToCheck)
	{
		if (entity->GetRoot() != root)
			Exit(entity);
	}

	TryEnter(root);
}

optional<PushInfo> Push::GetInfoRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return mInfo.RelativeTo(*relationPose);
	else
		return nullopt;
}

optional<Box> Push::GetBoxRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return mInfo.GetBox().RelativeTo(*relationPose);
	else
		return nullopt;
}

optional<vec<double, 3>> Push::GetDirectionRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return inverse(relationPose->Orientation) * mInfo.GetDirection();
	else
		return nullopt;
}

optional<Pose> Push::GetPoseRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return mInfo.GetBox().Pose.RelativeTo(*relationPose);
	else
		return nullopt;
}

bool Push::TryEnter(Entity *entity)
{
	if (const auto relationPose = entity->GetSpace().GetRelationPose(mSpace))
		return TryEnter(entity, *relationPose);
	else
		return false;
}

bool Push::TryEnter(Entity *entity, Pose entityPoseRelativeToSpace)
{
	const bool contacts = Intersects(entity, entityPoseRelativeToSpace, mInfo);
	bool foundTarget = false;

	for (auto&& child : entity->GetGestureEnterableChildren(contacts))
	{
		if (!foundTarget)
		{
			if
			(
				child->GetEffectiveIsPresented() and
				TryEnter(child, entityPoseRelativeToSpace.OffsetBy(child->GetPose()))
			)
				foundTarget = true;
		}
		else
			Exit(child);
	}

	if (!foundTarget and contacts and entity->GetPushTargetable())
	{
		Target(entity);
		foundTarget = true;
	}

	if (foundTarget)
	{
		if (!mEnteredEntities.count(entity))
			mEnteredEntities.emplace(entity, entity->AddDestroyedHandler([this, entity]() { mEnteredEntities.erase(entity); }));
	}
	else
		Exit(entity);

	return foundTarget;
}

void Push::Exit(Entity *entity)
{
	if (mEnteredEntities.count(entity))
	{
		Untarget(entity);
		mEnteredEntities.erase(entity);

		for (auto &&child : entity->GetChildren())
			Exit(child);
	}
}

AbsolutePush::AbsolutePush(Viewer *viewer, Space space) :
	Push(viewer, move(space))
{
}

AbsolutePush::AbsolutePush(Viewer *viewer, Space space, const Box &box, const vec<double, 3> &direction) :
	Push(viewer, move(space), box, direction)
{
}

void AbsolutePush::SetInfo(const PushInfo &info)
{
	const auto &oldInfo = exchange(mInfo, info);

	mUpdated();
	mInfoChanged(oldInfo, mInfo);
}

void AbsolutePush::SetPose(const Pose &pose)
{
	SetInfo(PushInfo(Box(pose, mInfo.GetBox().Size), mInfo.GetDirection()));
}

void AbsolutePush::SetBox(const Box &box)
{
	SetInfo(PushInfo(box, mInfo.GetDirection()));
}

void AbsolutePush::SetDirection(const vec<double, 3> &direction)
{
	SetInfo(PushInfo(mInfo.GetBox(), direction));
}
