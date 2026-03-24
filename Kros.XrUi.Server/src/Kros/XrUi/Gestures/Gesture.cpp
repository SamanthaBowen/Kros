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

#include "Gesture.hpp"

#include "Kros/XrUi/Entity.hpp"

using namespace std;
using namespace boost::signals2;
using namespace Kros::XrUi;
using namespace Kros::XrUi::Gestures;

Gesture::TargetInfo::TargetInfo(scoped_connection effectiveIsPresentedChangedConnection, scoped_connection destroyedConnection) :
	EffectiveIsPresentedChangedConnection(move(effectiveIsPresentedChangedConnection)),
	DestroyedConnection(move(destroyedConnection))
{
}

Gesture::Gesture(Viewer *viewer) :
	mViewer(viewer),
	mIsMade(true),
	mRoot(nullptr)
{
}

Gesture::~Gesture()
{
}

Viewer *Gesture::GetViewer() const
{
	return mViewer;
}

Root *Gesture::GetRoot() const
{
	return mRoot;
}

bool Gesture::GetIsMade() const
{
	return mIsMade;
}

void Gesture::Target(Entity *entity)
{
	if (!mTargets.count(entity))
	{
		mTargets.insert(entity);

		mTargetInfos.emplace
		(
			piecewise_construct,
			forward_as_tuple(entity),
			forward_as_tuple
			(
				entity->AddEffectiveIsPresentedChangedHandler
				(
					[this, entity](bool n)
					{
						Untarget(entity);
					}
				),
				entity->AddDestroyedHandler
				(
					[this, entity]()
					{
						mTargets.erase(entity);
						mTargetInfos.erase(entity);
					}
				)
			)
		);

		entity->OnTargetedByGesture(shared_from_this());
		HandleEntityTargeted(entity);
	}
}

void Gesture::Untarget(Entity *entity)
{
	if (mTargets.count(entity))
	{
		mTargetInfos.erase(entity);
		mTargets.erase(entity);
		entity->OnUntargetedByGesture(shared_from_this());
		HandleEntityUntargeted(entity);
	}
}

void Gesture::Unmake()
{
	// From what I can tell, "auto" without & should copy by-value.
	auto targets = move(mTargets);

	// Untarget all targets.
	for (const auto &target : targets)
	{
		/*
			HACK:
			In case an target entity gets destroyed while untargeting another entity, we need to check if it's still in our list.
		*/
		if (mTargetInfos.count(target))
		{
			target->OnUntargetedByGesture(shared_from_this());
			mTargetInfos.erase(target);
		}
	}

	// TODO: Assert mTargetInfos is empty.

	shared_ptr<Gesture> keepAlive = shared_from_this();

	mIsMade = false;
	mUnmade();
}
