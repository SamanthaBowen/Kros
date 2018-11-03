#include "Gesture.hpp"

#include "Unicorn/Xr/Entity.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;

Gesture::Gesture(const shared_ptr<Viewer> &viewer) :
	mViewer(viewer),
	mIsMade(true)
{
}

shared_ptr<Viewer> Gesture::GetViewer() const
{
	return mViewer;
}

bool Gesture::GetIsMade() const
{
	return mIsMade;
}

void Gesture::Target(Entity *entity)
{
	if (!mTargets.count(entity))
	{
		mTargets.insert(entitySp);
		mTargetsDestroyedConnections.emplace
		(
			entity,
			entity->AddDestroyedHandler
			(
				[this]()
				{
					mTargets.erase(entity);
					mTargetsDestroyedConnections.erase(entity);
				}
			)
		);
		entity->OnTargetedByGesture(shared_from_this());
	}
}

void Gesture::Untarget(Entity *entity)
{
	if (mTargets.count(entity))
	{
		mTargetsDestroyedConnections.erase(entity);
		mTargets.erase(entity);
		entity->OnUntargetedByGesture(shared_from_this());
	}
}

void Gesture::Unmake()
{
	mTargetsDestroyedConnections.clear();

	// From what I can tell, "auto" without & should copy by-value.
	auto targets = move(mTargets);

	// Untarget all targets.
	for (const auto &target : targets)
	{
		/*
			HACK:
			In case an target entity gets destroyed while untargeting another entity, we need to check if it's still in our list.
		*/
		if (mTargetsDestroyedConnections.count(target))
			target->OnUntargetedByGesture(shared_from_this());
	}

	shared_ptr<Gesture> keepAlive = shared_from_this();

	mIsMade = false;
	mUnmade();
}
