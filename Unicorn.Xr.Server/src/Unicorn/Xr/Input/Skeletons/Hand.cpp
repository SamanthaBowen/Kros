#include "Hand.hpp"

#include "Skeleton.hpp"

using namespace std;
using namespace Unicorn::Xr::Input::Skeletons;

Hand::Hand(Handedness side, Joint *wrist) :
	mSide(side),
	Carpus(wrist)
{
	// TODO: Carpus Tail Site (Cmc Average?)

	Skeleton::ConnectTree
	(
		Carpus,
		Palm.Center,
		Back.Center,
		Thumb.Cmc,
		FirstFinger.Cmc,
		SecondFinger.Cmc,
		ThirdFinger.Cmc,
		ForthFinger.Cmc
	);
}
