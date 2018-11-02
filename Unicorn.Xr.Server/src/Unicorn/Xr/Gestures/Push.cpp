#include "Push.hpp"

#include <limits>
#include <map>
#include <memory>
#include <utility>

#include <boost/optional.hpp>
#include <boost/qvm/mat_operations.hpp>

#include "Unicorn/Xr/Entity.hpp"

using namespace std;

using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Push::Push(const shared_ptr<Viewer> &viewer) :
	Gesture(viewer)
{
}

Push::Push(const shared_ptr<Viewer> &viewer, const Geometry::Box &box, const boost::qvm::vec<double, 3> &direction) :
	Gesture(viewer),
	mBox(box),
	mDirection(direction)
{
}

namespace
{
	bool Intersects(Entity *entity, const Box &box)
	{
		const Box &entityBox = entity->GetGestureBoundingBox();
		const Box &boxLocal = box.RelativeTo(entity->GetAbsolutePose());

		return bool(entityBox.Penetrates(boxLocal));
	}
}

void Push::InjectInto(Entity *entity)
{
	Propagate(entity);
}

Box Push::GetBox() const
{
	return mBox;
}

vec<double, 3> Push::GetDirection() const
{
	return mDirection;
}

Pose Push::GetPose() const
{
	return mBox.Pose;
}

bool Push::Propagate(Entity *entity)
{
	if (Intersects(entity, mBox))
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

		if (!foundTarget && entity->GetPushTargetable())
		{
			Target(entity);
			foundTarget = true;
		}

		if (foundTarget)
			mPropagatedEntities.emplace(entity, entity->AddDestroyedHandler([this, entity]() { mPropagatedEntities.erase(entity); }));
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

AbsolutePush::AbsolutePush(const shared_ptr<Viewer> &viewer) :
	Push(viewer)
{
}

AbsolutePush::AbsolutePush(const shared_ptr<Viewer> &viewer, const Box &box, const vec<double, 3> &direction) :
	Push(viewer, box, direction)
{
}

void AbsolutePush::SetPose(const Pose &pose)
{
	auto oldPose = exchange(mBox.Pose, pose);

	mBoxChanged(Box(oldPose, mBox.Size), Box(pose, mBox.Size));
	mUpdated();
}

void AbsolutePush::SetBox(const Box &box)
{
	auto oldBox = exchange(mBox, box);

	mBoxChanged(oldBox, box);
	mUpdated();
}

void AbsolutePush::SetDirection(const vec<double, 3> &direction)
{
	exchange(mDirection, direction);
	mUpdated();
}
