#include "Push.hpp"

#include <limits>
#include <map>
#include <memory>
#include <utility>

#include <boost/optional.hpp>
#include <boost/qvm/mat_operations.hpp>

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Root.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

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
	bool Intersects(Entity *entity, const Push &push)
	{
		if (const auto pushBox = push.GetBoxRelativeTo(entity->GetSpace()))
		{
			const Box &entityBox = entity->GetGestureBoundingBox();

			// TODO: Can `Penetrates` be replaced with `Intersects`? Maybe Box should have a `Intersects` in addition to `Penetrates`.
			return bool(entityBox.Penetrates(*pushBox));
		}
		else
			return false;
	}
}

void Push::InjectInto(Root *root)
{
	vector<Entity *> entitiesToCheck;
	entitiesToCheck.reserve(mPropagatedEntities.size());
	for (const auto &entityConnectionPair : mPropagatedEntities)
		entitiesToCheck.push_back(entityConnectionPair.first);

	for (const auto entity : entitiesToCheck)
	{
		if (entity->GetRoot() != root)
			Unpropagate(entity);
	}

	Propagate(root);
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

bool Push::Propagate(Entity *entity)
{
	if (Intersects(entity, *this))
	{
		bool foundTarget = false;

		for (auto &&child : entity->GetChildren())
		{
			if (!foundTarget)
			{
				if (Propagate(child))
					foundTarget = true;
			}
			else
				Unpropagate(child);
		}

		if (!foundTarget and entity->GetPushTargetable())
		{
			Target(entity);
			foundTarget = true;
		}

		if (foundTarget)
		{
			if (!mPropagatedEntities.count(entity))
				mPropagatedEntities.emplace(entity, entity->AddDestroyedHandler([this, entity]() { mPropagatedEntities.erase(entity); }));
		}
		else
			Unpropagate(entity);

		return foundTarget;
	}
	else
	{
		Unpropagate(entity);
		return false;
	}
}

void Push::Unpropagate(Entity *entity)
{
	if (mPropagatedEntities.count(entity))
	{
		Untarget(entity);
		mPropagatedEntities.erase(entity);

		for (auto &&child : entity->GetChildren())
			Unpropagate(child);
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
