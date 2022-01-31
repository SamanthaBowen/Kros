#include "VrGameLayer.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Layers;
using namespace Kros::Sdk::Simulator::Mockups::VrGame;

VrGameLayer::VrGameLayer(shared_ptr<World> world) :
	OgreVrLayer(OgreVrLayer::SpaceSpec::StageSpace, world->mScene.get(), Color(0, 0, 0)),
	mWorld(move(world))
{
}
