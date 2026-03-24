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

#include "TextSelectionSpan.hpp"

#include "Kros/XrUi/Reference/MeasurementUnits.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::XrUi;
using namespace Kros::XrUi::detail;
using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Reference;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets;

TextSelectionSpan::TextSelectionSpan() :
	mPlaneX0(AddChildUnowned(make_unique<Plane>(false))),
	mPlaneX1(AddChildUnowned(make_unique<Plane>(false))),
	mPlaneY0(AddChildUnowned(make_unique<Plane>(false))),
	mPlaneY1(AddChildUnowned(make_unique<Plane>(false))),
	mPlaneZ0(AddChildUnowned(make_unique<Plane>(false))),
	mPlaneZ1(AddChildUnowned(make_unique<Plane>(false)))
{
	double tauDiv4 = acos(0.0);

	mPlaneX0->SetOrientation(roty_quat(tauDiv4));
	mPlaneX1->SetOrientation(roty_quat(-tauDiv4));
	mPlaneY0->SetOrientation(rotx_quat(-tauDiv4));
	mPlaneY1->SetOrientation(rotx_quat(tauDiv4));

	mPlaneZ1->SetOrientation(roty_quat(2*tauDiv4));

	SetSize(0.1*m, 0.1*m, 0.1*m);
}

void TextSelectionSpan::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	const auto &material = newStyle.Model.Material;
	
	mPlaneX0->SetMaterial(material);
	mPlaneX1->SetMaterial(material);
	mPlaneY0->SetMaterial(material);
	mPlaneY1->SetMaterial(material);
	mPlaneZ0->SetMaterial(material);
	mPlaneZ1->SetMaterial(material);
}

void TextSelectionSpan::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	constexpr auto zeroLength = Length::from_value(0);

	const auto sizeHalf = newSize / 2;

	mPlaneX0->SetPosition(-X(sizeHalf), zeroLength, zeroLength);
	mPlaneX1->SetPosition(X(sizeHalf), zeroLength, zeroLength);
	mPlaneY0->SetPosition(zeroLength, -Y(sizeHalf), zeroLength);
	mPlaneY1->SetPosition(zeroLength, Y(sizeHalf), zeroLength);
	mPlaneZ0->SetPosition(zeroLength, zeroLength, -Z(sizeHalf));
	mPlaneZ1->SetPosition(zeroLength, zeroLength, -Z(sizeHalf));

	mPlaneX0->SetSize(ZY(newSize));
	mPlaneX1->SetSize(ZY(newSize));
	mPlaneY0->SetSize(XZ(newSize));
	mPlaneY1->SetSize(XZ(newSize));
	mPlaneZ0->SetSize(XY(newSize));
	mPlaneZ1->SetSize(XY(newSize));
}
