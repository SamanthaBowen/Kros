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

#include "RobotSword.hpp"

#include "Kros/Sdk/Simulator/detail/MaterialConverter.hpp"

using namespace std;
using namespace Kros::Aux::Graphics::Colors;
using namespace Kros::XrUi::Scenes;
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
