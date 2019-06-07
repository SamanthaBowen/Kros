#include "Arm.hpp"

#include "Skeleton.hpp"

using namespace std;
using namespace Unicorn::Xr::Input::Skeletons;

Arm::Arm(Handedness side) :
	mSide(side),
	Hand(side, &Wrist)
{
	Skeleton::ConnectChain
	(
		Shoulder,
		UpperArm,
		Elbow,
		Forearm,
		Wrist,
		Hand.Carpus
	);
}
