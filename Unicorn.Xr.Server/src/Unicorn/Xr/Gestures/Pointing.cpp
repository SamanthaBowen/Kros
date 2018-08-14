#include "Pointing.hpp"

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

Pointing::Pointing(const shared_ptr<Viewer> &viewer) :
	Gesture(viewer)
{
}

Pointing::Pointing(const shared_ptr<Viewer> &viewer, const Ray &ray) :
	Gesture(viewer),
	mRay(ray)
{
}

namespace
{
	optional<double> Distance(shared_ptr<Entity> entity, const Ray &ray)
	{
		const Box &box = entity->GetGestureBoundingBox();
		const Ray &rayLocal = entity->GetWorldToSelfTransformationMatrix() * ray;

		return rayLocal.Intersects(box);
	}
}

void Pointing::Propogate(shared_ptr<Entity> entity)
{
	if (entity->GetParent() == nullptr)
		PropogateImpl(entity);
}

Ray Pointing::GetRay() const
{
	return mRay;
}

bool Pointing::PropogateImpl(shared_ptr<Entity> entity)
{
	bool result = false;

	if (entity->GetPointingTargetable())
	{
		Target(entity);
		result = true;
	}

	multimap<double, shared_ptr<Entity>> cannidates;

	for (auto &&child : entity->GetChildren())
	{
		boost::optional<double> distance = Distance(child, mRay);

		if (distance)
			cannidates.insert(make_pair(*distance, child));
		else
			UntargetAll(child);
	}

	bool untargeting = false;

	for (auto &&cannidatePair : cannidates)
	{
		auto &&cannidate = cannidatePair.second;

		if (untargeting)
			UntargetAll(cannidate);
		else if (PropogateImpl(cannidate))
		{
			result = true;
			untargeting = true;
		}
	}

	return result;
}

void Pointing::UntargetAll(shared_ptr<Entity> entity)
{
	Untarget(entity);

	for (auto &&child : entity->GetChildren())
		UntargetAll(child);
}

AbsolutePointing::AbsolutePointing(const shared_ptr<Viewer> &viewer) :
	Pointing(viewer)
{
}

AbsolutePointing::AbsolutePointing(const shared_ptr<Viewer> &viewer, const Ray &ray) :
	Pointing(viewer, move(ray))
{
}

void AbsolutePointing::SetRay(const Ray &ray)
{
	exchange(mRay, ray);
	mUpdated();
}
