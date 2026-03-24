/*
	Kros
	Copyright © 2026 Samantha Bowen

	This program is free software: you can redistribute it and/or modify
	it under the terms of the GNU General Public License as published by
	the Free Software Foundation, version 3.

	This program is distributed in the hope that it will be useful,
	but WITHOUT ANY WARRANTY; without even the implied warranty of
	MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE.  See the
	GNU General Public License for more details.

	You should have received a copy of the GNU General Public License
	along with this program.  If not, see <https://www.gnu.org/licenses/>.
*/

#include "VrGameLayer.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Layers;
using namespace Kros::Sdk::Simulator::Mockups::VrGame;

VrGameLayer::VrGameLayer(shared_ptr<World> world) :
	OgreVrLayer(OgreVrLayer::SpaceSpec::StageSpace, world->mScene, Color(0, 0, 0)),
	mWorld(move(world))
{
}
