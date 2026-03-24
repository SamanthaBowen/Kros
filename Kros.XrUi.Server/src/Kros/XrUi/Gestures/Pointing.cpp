/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "Pointing.hpp"

#include <limits>
#include <map>
#include <memory>
#include <optional>
#include <utility>

#include <boost/qvm/mat_operations.hpp>

#include "Kros/XrUi/Entity.hpp"
#include "Kros/XrUi/Root.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::Utils::Geometry;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;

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
	optional<Length> Distance(Entity *entity, const Pointing &pointing)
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

optional<Ray> Pointing::GetRayRelativeTo(Space space) const
{
	if (const auto relationPose = space.GetRelationPose(mSpace))
		return mRay.RelativeTo(*relationPose);
	else
		return nullopt;
}

bool Pointing::TryEnter(Entity *entity)
{
	return TryEnter(entity, Distance(entity, *this).has_value());
}

bool Pointing::TryEnter(Entity *entity, bool contacts)
{
	// Pointing propagated, searching for target.

	bool foundTarget = false;

	// Looking for children to propagate to.
	multimap<Length, Entity*> cannidates;
	for (const auto child : entity->GetGestureEnterableChildren(contacts))
	{
		if (child->GetEffectiveIsPresented())
		{
			const optional<Length> distance = Distance(child, *this);

			if (distance)
				cannidates.insert(make_pair(*distance, child));
			else
				Exit(child);
		}
		else
			Exit(child);
	}

	for (auto &&cannidatePair : cannidates)
	{
		auto &&cannidate = cannidatePair.second;

		if (!foundTarget)
		{
			if (TryEnter(cannidate, true))
				foundTarget = true;
		}
		else
			Exit(cannidate);
	}

	// If we have not found a target child, check if current entity can be the target.
	if (!foundTarget and contacts and entity->GetPointingTargetable())
	{
		Target(entity);
		foundTarget = true;
	}

	// If we still have no target. Unpropogate ourselves.
	if (foundTarget)
	{
		if (!mEnteredEntities.count(entity))
			mEnteredEntities.emplace(entity, entity->AddDestroyedHandler([this, entity]() { mEnteredEntities.erase(entity); }));
	}
	else
		Exit(entity);

	return foundTarget;
}

void Pointing::Exit(Entity *entity)
{
	if (mEnteredEntities.count(entity))
	{
		Untarget(entity);
		mEnteredEntities.erase(entity);

		for (auto &&child : entity->GetChildren())
			Exit(child);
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
