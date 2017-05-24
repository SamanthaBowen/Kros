#include "Gesture.hpp"

using namespace std;
using namespace Unicorn::Xr::Gestures;

void Gesture::Unmake()
{
	shared_ptr<Gesture> keepAlive = shared_from_this();

	mUnmade();
}
