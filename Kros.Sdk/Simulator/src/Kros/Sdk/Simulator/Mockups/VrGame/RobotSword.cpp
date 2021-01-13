#include "RobotSword.hpp"

#include "Kros/Sdk/Simulator/detail/MaterialConverter.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Styling;
using namespace Kros::Sdk::Simulator::detail;
using namespace Kros::Sdk::Simulator::Mockups::VrGame;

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
