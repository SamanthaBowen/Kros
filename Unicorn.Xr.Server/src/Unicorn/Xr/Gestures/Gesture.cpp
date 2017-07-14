#include "Gesture.hpp"

#include "Unicorn/Xr/Entity.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Viewers;

Gesture::Gesture(const shared_ptr<Viewer> &viewer) :
	mViewer(viewer),
	mMade(true)
{
}

shared_ptr<Viewer> Gesture::GetViewer() const
{
	return mViewer;
}

bool Gesture::GetMade() const
{
	return mMade;
}

void Gesture::Target(shared_ptr<Entity> entity)
{
	entity->OnTargetedByGesture(shared_from_this());
}

void Gesture::Untarget(shared_ptr<Entity> entity)
{
	entity->OnUntargetedByGesture(shared_from_this());
}

void Gesture::Unmake()
{
	shared_ptr<Gesture> keepAlive = shared_from_this();

	mMade = false;
	mUnmade();
}
