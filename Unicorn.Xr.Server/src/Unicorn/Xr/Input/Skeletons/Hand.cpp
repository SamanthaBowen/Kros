#include "Hand.hpp"

#include "Skeleton.hpp"

using namespace std;
using namespace Unicorn::Xr::Input::Skeletons;

Hand::Hand(Handedness side, Joint *wrist) :
	mSide(side),
	Carpus(wrist)
{
	Skeleton::ConnectTree
	(
		Carpus,
		Thumb.Cmc,
		FirstFinger.Cmc,
		SecondFinger.Cmc,
		ThirdFinger.Cmc,
		ForthFinger.Cmc
	);
}
