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

#include "Corner.hpp"

#include "Kros/XrUi/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;
using namespace Kros::Utils::Geometry;

using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::detail;

Corner::Corner(Vec3<bool> position) :
	FramePiece("Frame Corner"),
	mPosition(position),
	mMode(Mode::Solid),
	mCube(AddChildUnowned(make_unique<Cube>()))
{
}

FramePiece::Mode Corner::GetMode() const
{
	return mMode;
}

void Corner::SetMode(Mode mode)
{
	mMode = mode;
	UpdateModel();
}

void Corner::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateModel();
}

void Corner::UpdateModel()
{
	constexpr auto zeroLength = Length::from_value(0);

	switch (mMode)
	{
		case Mode::Invisible:
			SetSpecifiedIsPresented(false);
			break;
		case Mode::Solid:
		case Mode::Wisp:
		{
			UpdateParts();
			SetSpecifiedIsPresented(true);
		}
			break;
	}

	UpdateMaterial();
}

void Corner::UpdateParts()
{
	Length outerThickness;
	Length innerThickness;
	
	switch (mMode)
	{
		case Mode::Wisp:
		default:
			outerThickness = GetTheme()->GetFrameWispOuterThickness();
			innerThickness = GetTheme()->GetFrameWispInnerThickness();
			break;
		case Mode::Solid:
			outerThickness = GetTheme()->GetFrameCornerOuterThickness();
			innerThickness = GetTheme()->GetFrameCornerInnerThickness();
			break;
	}
	
	const auto totalThickness = outerThickness + innerThickness;
	mCube->SetSize(totalThickness, totalThickness, totalThickness);
	
	const auto offsetScalar = (outerThickness - innerThickness)/2;
	
	vec<Length, 3> offset;
	
	X(offset) = mPosition.X() ? offsetScalar : -offsetScalar;
	Y(offset) = mPosition.Y() ? offsetScalar : -offsetScalar;
	Z(offset) = mPosition.Z() ? offsetScalar : -offsetScalar;
	
	mCube->SetPosition(offset);
}

void Corner::UpdateMaterial()
{
	const auto &style = GetEffectiveStyle();
	
	mCube->SetMaterial(style.Boxing.FrameMaterial);
}
