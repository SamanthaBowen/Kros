#include "Touch.hpp"

#include "Unicorn/Xr/Entity.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Viewers;

Touch::Touch(const shared_ptr<Viewer> &viewer) :
	Gesture(viewer)
{
}

Touch::Touch(const shared_ptr<Viewer> &viewer, const Sphere &sphere) :
	Gesture(viewer),
	mSphere(sphere)
{
}

static bool Intersects(shared_ptr<Entity> entity, const Sphere &sphere)
{
	const Box &box = entity->GetGestureBoundingBox();
	const Sphere &sphereLocal = sphere.RelativeTo(entity->GetAbsolutePose());

	return sphereLocal.Intersects(box);
}

void Touch::Propogate(shared_ptr<Entity> entity)
{
	if (entity->GetParent() == nullptr)
		PropogateImpl(entity);
}

Sphere Touch::GetSphere() const
{
	return mSphere;
}

bool Touch::PropogateImpl(shared_ptr<Entity> entity)
{
	if (Intersects(entity, mSphere))
	{
		if (entity->GetTouchTargetable())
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

void Touch::UntargetAll(shared_ptr<Entity> entity)
{
	Untarget(entity);

	for (auto &&child : entity->GetChildren())
		UntargetAll(child);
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
