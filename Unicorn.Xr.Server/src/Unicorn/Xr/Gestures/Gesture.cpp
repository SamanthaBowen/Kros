#include "Gesture.hpp"

#include "Unicorn/Xr/Entity.hpp"

using namespace std;
using namespace boost::signals2;
using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;

struct Gesture::TargetInfo
{
	scoped_connection EffectiveIsPresentedChangedConnection;
	scoped_connection DestroyedConnection;

	TargetInfo(scoped_connection effectiveIsPresentedChangedConnection, scoped_connection destroyedConnection) :
		EffectiveIsPresentedChangedConnection(move(effectiveIsPresentedChangedConnection)),
		DestroyedConnection(move(destroyedConnection))
	{
	}
};

Gesture::Gesture(Viewer *viewer) :
	mViewer(viewer),
	mIsMade(true)
{
}

Gesture::~Gesture()
{
}

Viewer *Gesture::GetViewer() const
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
		mTargets.insert(entity);

		mTargetInfos.emplace
		(
			piecewise_construct,
			forward_as_tuple(entity),
			forward_as_tuple
			(
				entity->AddEffectiveIsPresentedChangedHandler
				(
					[this, entity](bool o, bool n)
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
	}
}

void Gesture::Untarget(Entity *entity)
{
	if (mTargets.count(entity))
	{
		mTargetInfos.erase(entity);
		mTargets.erase(entity);
		entity->OnUntargetedByGesture(shared_from_this());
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
