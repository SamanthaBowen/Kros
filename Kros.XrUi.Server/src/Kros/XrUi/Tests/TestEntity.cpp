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

#include "TestEntity.hpp"

#include <cmath>
#include <boost/qvm/quat_operations.hpp>

#include "Kros/XrUi/detail/Theme.hpp"
#include "Kros/XrUi/detail/Parts/Cube.hpp"

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"
#include "Kros/XrUi/Scenes/Materials/FallbackMaterial.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Tests;

TestEntity::TestEntity(int extra) :
	MovableEntity("Test Entity")
{
	mCube = AddChildUnowned(make_unique<Cube>(FallbackMaterial()));

	if (extra > 0)
	{
		auto next = make_unique<TestEntity>(extra - 1);

		auto &&orientation = rotx_quat<double>( acos(-1.0)*2 * (1.0/64.0) );

		next->SetPose(Pose(0*m, 2*m, 0*m, orientation));

		AddChild(move(next));
	}
}

TestEntity::~TestEntity()
{
}
