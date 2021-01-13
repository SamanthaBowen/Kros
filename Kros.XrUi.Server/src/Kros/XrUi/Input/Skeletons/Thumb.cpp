#include "Thumb.hpp"

#include "Skeleton.hpp"

using namespace std;
using namespace Kros::XrUi::Input::Skeletons;

Thumb::Thumb()
{
	Skeleton::ConnectChain
	(
		Cmc,
		Metacarpal,
		Mcp,
		ProximalPhalanx,
		Ip,
		DistalPhalanx,
		Tip
	);
}
