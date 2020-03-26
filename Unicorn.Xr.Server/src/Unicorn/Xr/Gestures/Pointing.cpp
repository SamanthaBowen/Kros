#include "Pointing.hpp"

#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <utility>

#include <boost/qvm/mat_operations.hpp>

#include "Unicorn/Xr/Entity.hpp"
#include "Unicorn/Xr/Root.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Pointing::Pointing(Viewer *viewer) :
	Gesture(viewer)
{
}

Pointing::Pointing(Viewer *viewer, const Ray &ray) :
	Gesture(viewer),
	mRay(ray)
{
}

namespace
{
	optional<double> Distance(Entity *entity, const Ray &ray)
	{
		const Box &boxAbsolute = entity->GetAbsoluteGestureBoundingBox();

		return ray.Intersects(boxAbsolute);
	}
}

void Pointing::InjectInto(Root *root)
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

Ray Pointing::GetRay() const
{
	return mRay;
}

bool Pointing::Propagate(Entity *entity)
{
	if (Distance(entity, mRay))
		return PropagateImpl(entity);
	else
	{
		Unpropagate(entity);
		return false;
	}
}

bool Pointing::PropagateImpl(Entity *entity)
{
	// Pointing propagated, searching for target.

	bool foundTarget = false;

	// Looking for children to propagate to.
	multimap<double, Entity*> cannidates;
	for (auto &&child : entity->GetChildren())
	{
		optional<double> distance = Distance(child, mRay);

		if (distance)
			cannidates.insert(make_pair(*distance, child));
		else
			Unpropagate(child);
	}

	for (auto &&cannidatePair : cannidates)
	{
		auto &&cannidate = cannidatePair.second;

		if (!foundTarget)
		{
			if (PropagateImpl(cannidate))
				foundTarget = true;
		}
		else
			Unpropagate(cannidate);
	}

	// If we have not found a target child, check if current entity can be the target.
	if (!foundTarget && entity->GetPointingTargetable())
	{
		Target(entity);
		foundTarget = true;
	}

	// If we still have no target. Unpropogate ourselves.
	if (foundTarget)
	{
		if (!mPropagatedEntities.count(entity))
			mPropagatedEntities.emplace(entity, entity->AddDestroyedHandler([this, entity]() { mPropagatedEntities.erase(entity); }));
	}
	else
		Unpropagate(entity);

	return foundTarget;
}

void Pointing::Unpropagate(Entity *entity)
{
	if (mPropagatedEntities.count(entity))
	{
		Untarget(entity);
		mPropagatedEntities.erase(entity);

		for (auto &&child : entity->GetChildren())
			Unpropagate(child);
	}
}

AbsolutePointing::AbsolutePointing(Viewer *viewer) :
	Pointing(viewer)
{
}

AbsolutePointing::AbsolutePointing(Viewer *viewer, const Ray &ray) :
	Pointing(viewer, move(ray))
{
}

void AbsolutePointing::SetRay(const Ray &ray)
{
	exchange(mRay, ray);
	mUpdated();
}
