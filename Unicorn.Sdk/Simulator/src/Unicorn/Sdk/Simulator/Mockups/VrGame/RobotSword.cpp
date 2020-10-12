#include "RobotSword.hpp"

#include "Unicorn/Sdk/Simulator/detail/MaterialConverter.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Sdk::Simulator::detail;
using namespace Unicorn::Sdk::Simulator::Mockups::VrGame;

RobotSword::RobotSword(World *world) :
	Sword(world, "Sword Robot.mesh")
{
	const auto handleMaterial =
		PhongMaterial
		(
			Color(0, 0, 0),
			Color(0, 0, 0),
			Color(0.25, 0.25, 0.25)
		);

	const auto bladeMaterial =
		PhongMaterial
		(
			Color(0, 0, 0),
			Color(0.75, 0.75, 0),
			Color(0.75, 0.75, 0),
			Color(1, 1, 1),
			64
		);

	mHandle->setMaterial(MaterialConverter::GetMaterial(handleMaterial));
	mBlade->setMaterial(MaterialConverter::GetMaterial(bladeMaterial));
}
