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

#include "Face.hpp"

#include <boost/qvm/vec_access.hpp>

#include "Kros/XrUi/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::detail;

Face::Face(Axis axis, bool position) :
	FramePiece("Frame Face"),
	mPosition({ axis, position }),
	mSize({ 0, 0 }),
	mMode(Mode::Solid),
	//mPlane(AddChildUnowned(make_unique<Plane>(false)))
	mInner(AddChildUnowned(make_unique<InsideOutCube>(false))),
	//mOuter(AddChildUnowned(make_unique<Cube>(false)))
	mOuter(AddChildUnowned(make_unique<Cube>()))
{
}

FramePiece::Mode Face::GetMode() const
{
	return mMode;
}

void Face::SetMode(Mode mode)
{
	mMode = mode;
	UpdateModel();
}

vec<Length, 2> Face::GetWidthAndHeight() const
{
	return mSize;
}

void Face::SetWidthAndHeight(const vec<Length, 2> &widthAndHeight)
{
	mSize = widthAndHeight;
	UpdateParts();
}

Length Face::GetOuterThickness() const
{
	const auto &faces = GetEffectiveStyle().Layout.Framing.Faces;

	switch (mPosition.Axis)
	{
		case Axis::X:
			return mPosition.Position ? faces.GetThickness().Right : faces.GetThickness().Left;
		case Axis::Y:
			return mPosition.Position ? faces.GetThickness().Top : faces.GetThickness().Bottom;
		case Axis::Z:
			return mPosition.Position ? faces.GetThickness().Front : faces.GetThickness().Back;
	}

	throw logic_error("Invalid Axis Value");
}

void Face::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateModel();
}

void Face::HandleIsBeingGrabbedChanged(bool oldIsGrabbed, bool newIsGrabbed)
{
	UpdateMaterial();
}

void Face::UpdateModel()
{
	switch (mMode)
	{
		case Mode::Invisible:
			SetSpecifiedIsPresented(false);
            //mPlane->SetIsDoubleSided(false);
			break;
		case Mode::Solid:
			//mPlane->SetIsDoubleSided(true);
			UpdateParts();
			//mInner->SetSpecifiedIsPresented(true);
			mInner->SetSpecifiedIsPresented(false);
			mOuter->SetSpecifiedIsPresented(true);
			SetSpecifiedIsPresented(true);
            break;
		case Mode::Wisp:
            //mPlane->SetIsDoubleSided(false);
			UpdateParts();
			//mInner->SetSpecifiedIsPresented(true);
			mInner->SetSpecifiedIsPresented(false);
			mOuter->SetSpecifiedIsPresented(false);
			SetSpecifiedIsPresented(true);
			break;
	}

	UpdateMaterial();
}

void Face::UpdateParts()
{
	constexpr auto zeroLength = Length::from_value(0);
	
	Length innerThickness;
	Length outerThickness;
	
	switch (mMode)
	{
		case Mode::Wisp:
		default:
			innerThickness = GetTheme()->GetFrameWispInnerThickness();
			break;
		case Mode::Solid:
			innerThickness = GetTheme()->GetFrameFaceInnerThickness();
			break;
	}

	outerThickness = GetOuterThickness();
	
	mInner->SetSize(X(mSize), Y(mSize), innerThickness);
	mOuter->SetSize(X(mSize), Y(mSize), outerThickness);
	
	mInner->SetPosition(zeroLength, zeroLength, innerThickness/2);
	mOuter->SetPosition(zeroLength, zeroLength, -outerThickness/2);
	
	SetGestureBoundingBox
	(
		Pose(zeroLength, zeroLength, (innerThickness - outerThickness)/2),
		vec<Length, 3> { X(mSize), Y(mSize), innerThickness + outerThickness }
	);
}

void Face::UpdateMaterial()
{
	const auto &style = GetEffectiveStyle();
	const auto material = style.Boxing.FrameMaterial;

	if (mMode == Mode::Solid and GetIsBeingGrabbed())
	{
		//mPlane->SetMaterial(material);
		mInner->SetMaterial(material);
		mOuter->SetMaterial(material);
	}
	else if (mMode == Mode::Solid)
	{
		//mPlane->SetMaterial(material);
		mInner->SetMaterial(material);
		mOuter->SetMaterial(material);
	}
	else
	{
		//mPlane->SetMaterial(material);
		mInner->SetMaterial(material);
	}
}
