#include "Gesture.hpp"

#include "Unicorn/Xr/Entity.hpp"

using namespace std;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::Gestures;

Gesture::Gesture() :
	mMade(true)
{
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
