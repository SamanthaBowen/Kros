#include "Gesture.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;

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

	mUnmade();
}
