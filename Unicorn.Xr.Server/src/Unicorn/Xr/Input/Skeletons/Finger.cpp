#include "Finger.hpp"

#include "Skeleton.hpp"

using namespace std;
using namespace Unicorn::Xr::Input::Skeletons;

Finger::Finger()
{
	Skeleton::ConnectChain
	(
		Cmc,
		Metacarpal,
		Mcp,
		ProximalPhalanx,
		Pip,
		IntermediatePhalanx,
		Dip,
		DistalPhalanx,
		Tip
	);
}
