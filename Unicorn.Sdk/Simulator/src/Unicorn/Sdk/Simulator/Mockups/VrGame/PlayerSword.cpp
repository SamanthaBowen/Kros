#include "PlayerSword.hpp"

#include "Unicorn/Sdk/Simulator/detail/MaterialConverter.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Sdk::Simulator::detail;
using namespace Unicorn::Sdk::Simulator::Mockups::VrGame;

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
