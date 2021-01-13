#include "PlayerSword.hpp"

#include "Kros/Sdk/Simulator/detail/MaterialConverter.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Styling;
using namespace Kros::Sdk::Simulator::detail;
using namespace Kros::Sdk::Simulator::Mockups::VrGame;

PlayerSword::PlayerSword(World *world) :
	Sword(world, "Sword Player.mesh")
{
	const auto bladeMaterial =
		PhongMaterial
		(
			Color(0, 0, 0),
			Color(0.5, 0.5, 0.5),
			Color(0.75, 0.75, 0.75),
			Color(1, 1, 1),
			64
		);

	mBlade->setMaterial(MaterialConverter::GetMaterial(bladeMaterial));
}
