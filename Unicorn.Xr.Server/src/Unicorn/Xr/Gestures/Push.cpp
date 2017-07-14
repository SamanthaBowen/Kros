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
using namespace Unicorn::Xr::Viewers;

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

static bool Intersects(shared_ptr<Entity> entity, const Box &box)
{
	const Box &entityBox = entity->GetGestureBoundingBox();
	const Box &boxLocal = box.RelativeTo(entity->GetAbsolutePose());

	return bool(entityBox.Penetrates(boxLocal));
}

void Push::Propogate(shared_ptr<Entity> entity)
{
	if (entity->GetParent() == nullptr)
		PropogateImpl(entity);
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

bool Push::PropogateImpl(shared_ptr<Entity> entity)
{
	if (Intersects(entity, mBox))
	{
		if (entity->GetPushTargetable())
			Target(entity);

		for (auto &&child : entity->GetChildren())
		{
			if (!PropogateImpl(child))
				UntargetAll(child);
		}

		return true;
	}
	else
		return false;
}

void Push::UntargetAll(shared_ptr<Entity> entity)
{
	Untarget(entity);

	for (auto &&child : entity->GetChildren())
		UntargetAll(child);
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
