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

#include "Cursor.hpp"

#include <Kros/XrUi/detail/Theme.hpp>
#include <Kros/XrUi/detail/Parts/Cube.hpp>
#include <Kros/XrUi/Reference/Colors.hpp>
#include <Kros/XrUi/Reference/MeasurementUnits.hpp>

using namespace std;
using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Scenes;
using namespace Kros::XrUi::Styling;

using namespace Kros::Sdk::Simulator;

Cursor::Cursor() :
	StylableEntity("Cursor"),
	mMode(Mode::Normal),
	mCube(AddChildUnowned(make_unique<Cube>(vec<Length, 3>{ 0.01*m, 0.01*m, 0.01*m }))),
	mLight(AddChildUnowned(make_unique<PointLight>()))
{
	// TODO: Configure Light
}

Cursor::~Cursor()
{
}

Cursor::Mode Cursor::GetMode() const
{
	return mMode;
}

void Cursor::SetMode(Cursor::Mode mode)
{
	mMode = mode;

	switch (mMode)
	{
		case Mode::Normal:
		default:
			SetSpecifiedStyle
			(
				StyleBlock
				{
					ColorStyleSpec
					{
						ColoraSpec::Unspecified,
						ColoraSpec::Unspecified,
						DodgerBlue
					}
				}
			);
			break;
		case Mode::Push:
			SetSpecifiedStyle
			(
				StyleBlock
				{
					ColorStyleSpec
					{
						ColoraSpec::Unspecified,
						ColoraSpec::Unspecified,
						Tomato
					}
				}
			);
			break;
	}
}

void Cursor::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	// TODO: Use Style Material instead and use Type Selector with PseudoTag.
	if (mCube)
		mCube->SetMaterial(GetEffectiveStyle().Model.AccentMaterial);
}
