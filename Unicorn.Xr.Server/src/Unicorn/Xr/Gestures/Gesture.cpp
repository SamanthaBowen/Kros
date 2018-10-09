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
	const auto entitySp = entity->shared_from_this();

	if (!mTargets.count(entitySp))
	{
		mTargets.insert(entitySp);
		entity->OnTargetedByGesture(shared_from_this());
	}
}

void Gesture::Untarget(Entity *entity)
{
	const auto entitySp = entity->shared_from_this();

	if (mTargets.count(entitySp))
	{
		mTargets.erase(entitySp);
		entity->OnUntargetedByGesture(shared_from_this());
	}
}

void Gesture::Unmake()
{
	// From what I can tell, "auto" without & should copy by-value.
	auto targets = move(mTargets);

	// Untarget all targets.
	for (const auto &target : targets)
		target->OnUntargetedByGesture(shared_from_this());

	shared_ptr<Gesture> keepAlive = shared_from_this();

	mIsMade = false;
	mUnmade();
}
