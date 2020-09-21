#include "VrGameLayer.hpp"

using namespace std;
using namespace Unicorn::Aux::Graphics::Colors;
using namespace Unicorn::Xr::Layers;
using namespace Unicorn::Sdk::Simulator::Mockups::VrGame;

VrGameLayer::VrGameLayer() :
	VrGameLayer(make_unique<World>())
{
}

VrGameLayer::VrGameLayer(unique_ptr<World> world) :
	OgreVrLayer(OgreVrLayer::SpaceSpec::StageSpace, world->mScene.get(), Colora(0, 1, 1, 7.0 / 8.0)),
	mWorld(move(world))
{
}
