#include "Touch.hpp"

#include "Kros/XrUi/Entity.hpp"
#include "Kros/XrUi/Root.hpp"

using namespace std;

using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;

Touch::Touch(Viewer *viewer, Space space) :
	Gesture(viewer),
	mSpace(space)
{
}

Touch::Touch(Viewer *viewer, Space space, const Sphere &sphere) :
	Gesture(viewer),
	mSpace(space),
	mSphere(sphere)
{
}

namespace
{
	bool Intersects(Entity *entity, const Touch &touch)
	{
		if (const auto sphere = touch.GetSphereRelativeTo(entity->GetSpace()))
		{
			const Box &box = entity->GetGestureBoundingBox();

			//return sphere->Intersects(box);
			return box.Intersects(*sphere);
		}
		else
			return false;
	}
}

void Touch::InjectInto(Root *root)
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

optional<Sphere> Touch::GetSphereRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return mSphere.RelativeTo(*relationPose);
	else
		return nullopt;
}

bool Touch::TryEnter(Entity *entity)
{
	const bool contacts = Intersects(entity, *this);
	bool foundTarget = false;

	for (auto &&child : entity->GetGestureEnterableChildren(contacts))
	{
		if (child->GetEffectiveIsPresented() and TryEnter(child))
			foundTarget = true;
	}

	// Both the parent and the child can be targeted at the same time.
	if (contacts and entity->GetTouchTargetable())
	{
		Target(entity);
		foundTarget = true;
	}

	if (foundTarget)
	{
		if (!mEnteredEntities.count(entity))
		{
			mEnteredEntities.emplace
			(
				entity,
				entity->AddDestroyedHandler
				(
					[this, entity]()
					{
						mEnteredEntities.erase(entity);
					}
				)
			);
		}
	}
	else
		Exit(entity);

	return foundTarget;
}

void Touch::Exit(Entity *entity)
{
	if (mEnteredEntities.count(entity))
	{
		Untarget(entity);
		mEnteredEntities.erase(entity);

		for (auto &&child : entity->GetChildren())
			Exit(child);
	}
}

AbsoluteTouch::AbsoluteTouch(Viewer *viewer, Space space) :
	Touch(viewer, space)
{
}

AbsoluteTouch::AbsoluteTouch(Viewer *viewer, Space space, const Sphere &sphere) :
	Touch(viewer, space, sphere)
{
}

void AbsoluteTouch::SetSphere(const Sphere &sphere)
{
	const auto oldSphere = exchange(mSphere, sphere);

	mUpdated();
	mSphereChanged(oldSphere, mSphere);
}
