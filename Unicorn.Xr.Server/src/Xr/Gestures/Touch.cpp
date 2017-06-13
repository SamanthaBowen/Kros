#include "Touch.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Touch::Touch(Sphere &&sphere) :
	mSphere(move(sphere))
{
}

static bool Intersects(shared_ptr<Entity> entity, const Sphere &sphere)
{
	const Box &box = entity->GetGestureBoundingBox();
	const Sphere &sphereLocal = Sphere::MutliplyToSphere(inverse(entity->GetSelfToWorldTransformationMatrix()), sphere);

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

void Touch::PropogateImpl(shared_ptr<Entity> entity)
{
	if (entity->GetTouchTargetable())
		Target(entity);

	for (auto &&child : entity->GetChildren())
	{
		if (Intersects(child, mSphere))
			PropogateImpl(child);
		else
			UntargetAll(child);
	}
}

void Touch::UntargetAll(shared_ptr<Entity> entity)
{
	Untarget(entity);

	for (auto &&child : entity->GetChildren())
		UntargetAll(child);
}

AbsoluteTouch::AbsoluteTouch(Sphere &&sphere) :
	Touch(move(sphere))
{
}

void AbsoluteTouch::SetSphere(const Sphere &sphere)
{
	auto &&oldSphere = exchange(mSphere, sphere);

	mUpdated();
}
