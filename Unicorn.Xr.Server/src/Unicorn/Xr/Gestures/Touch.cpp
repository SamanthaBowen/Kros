#include "Touch.hpp"

#include "Unicorn/Xr/Entity.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Touch::Touch(const shared_ptr<Viewer> &viewer) :
	Gesture(viewer)
{
}

Touch::Touch(const shared_ptr<Viewer> &viewer, const Sphere &sphere) :
	Gesture(viewer),
	mSphere(sphere)
{
}

namespace
{
	bool Intersects(Entity *entity, const Sphere &sphere)
	{
		const Box &boxAbsolute = entity->GetAbsoluteGestureBoundingBox();

		return sphere.Intersects(boxAbsolute);
	}
}

void Touch::InjectInto(Entity *entity)
{
	Propagate(entity);
}

Sphere Touch::GetSphere() const
{
	return mSphere;
}

bool Touch::Propagate(Entity *entity)
{
	if (Intersects(entity, mSphere))
	{
		bool foundTarget = false;

		for (auto &&child : entity->GetChildren())
		{
			if (Propagate(child))
				foundTarget = true;
		}

		// Both the parent and the child can be targeted at the same time.
		if (entity->GetTouchTargetable())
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

void Touch::Unpropagate(Entity *entity)
{
	if (mPropagatedEntities.count(entity))
	{
		Untarget(entity);
		mPropagatedEntities.erase(entity);

		for (auto &&child : entity->GetChildren())
			Unpropagate(child);
	}
}

AbsoluteTouch::AbsoluteTouch(const shared_ptr<Viewer> &viewer) :
	Touch(viewer)
{
}

AbsoluteTouch::AbsoluteTouch(const shared_ptr<Viewer> &viewer, const Sphere &sphere) :
	Touch(viewer, sphere)
{
}

void AbsoluteTouch::SetSphere(const Sphere &sphere)
{
	exchange(mSphere, sphere);
	mUpdated();
}
