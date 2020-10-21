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

using namespace Unicorn::Utils::Geometry;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;

Pointing::Pointing(Viewer *viewer, Space space) :
	Gesture(viewer)
{
}

Pointing::Pointing(Viewer *viewer, Space space, const Ray &ray) :
	Gesture(viewer),
	mSpace(move(space)),
	mRay(ray)
{
}

namespace
{
	optional<double> Distance(Entity *entity, const Pointing &pointing)
	{
		if (const auto ray = pointing.GetRayRelativeTo(entity->GetSpace()))
		{
			// TODO: return ray->Intersects(entity->GetGestureBoundingBox());
			return entity->GetGestureBoundingBox().Intersects(*ray);
		}
		else
			return nullopt;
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

optional<Ray> Pointing::GetRayRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return mRay.RelativeTo(*relationPose);
	else
		return nullopt;
}

bool Pointing::Propagate(Entity *entity)
{
	if (Distance(entity, *this))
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
		optional<double> distance = Distance(child, *this);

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
	if (!foundTarget and entity->GetPointingTargetable())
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

AbsolutePointing::AbsolutePointing(Viewer *viewer, Space space) :
	Pointing(viewer, move(space))
{
}

AbsolutePointing::AbsolutePointing(Viewer *viewer, Space space, const Ray &ray) :
	Pointing(viewer, move(space), move(ray))
{
}

void AbsolutePointing::SetRay(const Ray &ray)
{
	exchange(mRay, ray);
	mUpdated();
}
