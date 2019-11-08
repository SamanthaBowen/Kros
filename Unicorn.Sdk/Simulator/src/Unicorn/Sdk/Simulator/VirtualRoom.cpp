#include "VirtualRoom.hpp"

#include <boost/qvm/quat_operations.hpp>
#include <Unicorn/Utils/Math/Constants.hpp>

#include <Unicorn/Xr/detail/Parts/InsideOutCube.hpp>
#include <Unicorn/Xr/detail/Parts/Plane.hpp>
#include <Unicorn/Xr/Reference/Metric.hpp>

using namespace std;
using namespace boost::qvm;
using namespace Unicorn::Utils::Math;

using namespace Unicorn::Xr;
using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Reference;

using namespace Unicorn::Sdk::Simulator;

VirtualRoom::VirtualRoom(const Theme &theme) :
	MovableEntity("Virtual Room")
{
	{
		auto fakeSky = make_unique<InsideOutCube>();
		fakeSky->SetSize(2048*m, 2048*m, 2048*m);
		fakeSky->SetOrientation(roty_quat(-tau/4)*rotx_quat(tau/4));
		fakeSky->SetMaterial(theme.GetSkyMaterial());
		AddChild(move(fakeSky));
		
		auto floor = make_unique<Plane>(false);
		floor->SetSize(512*m, 512*m);
		floor->SetOrientation(rotx_quat(-tau/4));
		floor->SetMaterial(theme.GetFloorMaterial());
		AddChild(move(floor));
	}
}
