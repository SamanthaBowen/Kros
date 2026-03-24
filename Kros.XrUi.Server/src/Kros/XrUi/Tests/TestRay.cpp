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

#include "TestRay.hpp"

#include "Kros/XrUi/detail/Parts/Cube.hpp"
#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;
using namespace boost::qvm;
using namespace boost::units;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Tests;

TestRay::TestRay() :
	StylableEntity("Test Ray"),
	mSkip(25*cm),
	mLength(1*m),
	mCube(AddChildUnowned(make_unique<Cube>()))
{
	UpdateCube();
}

TestRay::~TestRay()
{
}

void TestRay::SetDirection(vec<double, 3> direction)
{
	const auto crossProduct = cross(vec<double, 3> { 0, 0, -1 }, normalized(direction));

	SetOrientation(rot_quat(normalized(crossProduct), asin(mag(crossProduct))));
}

void TestRay::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	// TODO: Use Style Material instead and use Type Selector?
	mCube->SetMaterial(newStyle.Model.AccentMaterial);
}

void TestRay::UpdateCube()
{
	constexpr auto zeroLength = quantity<si::length>::from_value(0);

	mCube->SetPose(zeroLength, zeroLength, -mSkip - mLength/2);
	mCube->SetSize(1*cm, 1*cm, mLength);
}
