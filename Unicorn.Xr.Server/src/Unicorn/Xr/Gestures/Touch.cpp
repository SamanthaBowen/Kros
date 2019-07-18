#include "Touch.hpp"

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Root.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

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
		if (const auto sphere = touch.GetSphereRelativeTo(entity->GetRoot()->GetSpace()))
		{
			const Box &boxAbsolute = entity->GetAbsoluteGestureBoundingBox();

			return sphere->Intersects(boxAbsolute);
		}
		else
			return false;
	}
}

void Touch::InjectInto(Root *root)
{
	Propagate(root);
}

optional<Sphere> Touch::GetSphereRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return mSphere.RelativeTo(*relationPose);
	else
		return nullopt;
}

bool Touch::Propagate(Entity *entity)
{
	if (Intersects(entity, *this))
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
		{
			if (!mPropagatedEntities.count(entity))
			{
				mPropagatedEntities.emplace
				(
					entity,
					entity->AddDestroyedHandler
					(
						[this, entity]()
						{
							cerr << "Touched Entity Destroyed: " << hex << uintptr_t(entity) << endl;
							cerr << "Touch With Destroyed Entity: " << hex << uintptr_t(this) << endl;
							mPropagatedEntities.erase(entity);
						}
					)
				);
			}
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
