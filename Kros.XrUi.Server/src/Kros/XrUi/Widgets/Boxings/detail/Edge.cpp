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

#include "Edge.hpp"

#include <boost/qvm/vec_access.hpp>
#include "Kros/XrUi/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::detail;

Edge::Edge(Axis axis, vec<bool, 2> position) :
	FramePiece("Frame Edge"),
	mPosition({ axis, position }),
	mLength(Geometry::Length(0)),
	mMode(Mode::Solid),
	mCube(AddChildUnowned(make_unique<Cube>()))
{
}

FramePiece::Mode Edge::GetMode() const
{
	return mMode;
}

void Edge::SetMode(Mode mode)
{
	mMode = mode;
	UpdateModel();
}

Length Edge::GetLength() const
{
	return mLength;
}

void Edge::SetLength(Length length)
{
	SetLength(length);
	UpdateParts();
}

void Edge::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateModel();
}

void Edge::HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched)
{
	FramePiece::HandleIsBeingTouchedChanged(oldIsTouched, newIsTouched);
	UpdateMaterial();
}

void Edge::UpdateModel()
{
	constexpr auto zeroLength = Length::from_value(0);
	const auto length = GetLength();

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

void Edge::UpdateParts()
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
	mCube->SetSize(GetLength(), totalThickness, totalThickness);
	
	const auto offsetScalar = (outerThickness - innerThickness)/2;
	
	vec<Length, 3> offset;
	
	X(offset) = Length::from_value(0.0);
	
	switch (mPosition.Axis)
	{
		case Axis::X:
			Y(offset) = X(mPosition.Position) ? offsetScalar : -offsetScalar;
			Z(offset) = Y(mPosition.Position) ? offsetScalar : -offsetScalar;
			break;
		case Axis::Y:
			Y(offset) = Y(mPosition.Position) ? -offsetScalar : offsetScalar;
			Z(offset) = X(mPosition.Position) ? offsetScalar : -offsetScalar;
			break;
		case Axis::Z:
			Y(offset) = Y(mPosition.Position) ? offsetScalar : -offsetScalar;
			Z(offset) = X(mPosition.Position) ? offsetScalar : -offsetScalar;
			break;
	}
	
	mCube->SetPosition(offset);
}

void Edge::UpdateMaterial()
{
	const auto &style = GetEffectiveStyle();
	
	mCube->SetMaterial(style.Boxing.FrameMaterial);
}
