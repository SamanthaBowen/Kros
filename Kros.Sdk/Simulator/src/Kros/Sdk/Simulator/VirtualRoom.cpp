#include "VirtualRoom.hpp"

#include <boost/qvm/quat_operations.hpp>
#include <Kros/Utils/Math/Constants.hpp>

#include <Kros/XrUi/detail/Theme.hpp>
#include <Kros/XrUi/detail/Parts/InsideOutCube.hpp>
#include <Kros/XrUi/detail/Parts/Plane.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Math;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Reference;

using namespace Kros::Sdk::Simulator;

VirtualRoom::VirtualRoom(const Theme &theme) :
	MovableEntity("Virtual Room")
{
	{
		auto fakeSky = make_unique<InsideOutCube>();
		fakeSky->SetSize(4096*m, 4096*m, 4096*m);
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
