#include "Face.hpp"

#include <boost/qvm/vec_access.hpp>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets::detail::Framing;

Face::Face(Axis axis, bool position) :
	FramePiece("Frame Face"),
	mPosition({ axis, position }),
	mMode(Mode::Solid),
	mIsHighlightedSpecified(false),
	//mPlane(AddChildUnowned(make_unique<Plane>(Material::Regular, false)))
	mInner(AddChildUnowned(make_unique<InsideOutCube>(Material::Regular))),
	mOuter(AddChildUnowned(make_unique<Cube>(Material::Regular)))
{
}

void Face::SetMode(Mode mode)
{
	mMode = mode;
	UpdateModel();
}

void Face::SetIsHighlighted(bool isHighlighted)
{
	mIsHighlightedSpecified = isHighlighted;
	UpdateHighlighted();
}

vec<Length, 2> Face::GetWidthAndHeight() const
{
	return XY(GetSize());
}

void Face::SetWidthAndHeight(const vec<Length, 2> &widthAndHeight)
{
	SetSize({X(widthAndHeight), Y(widthAndHeight), Z(GetSize())});
}

void Face::HandleThemeChanged()
{
	UpdateModel();
}

void Face::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	const auto innerThickness = GetTheme()->GetFrameFaceInnerThickness();
	const auto outerThickness = GetTheme()->GetFrameFaceInnerThickness();
	
	//mPlane->SetSize(XY(newSize));
	mInner->SetSize(X(newSize), Y(newSize), innerThickness);
	mOuter->SetSize(X(newSize), Y(newSize), outerThickness);
}

void Face::HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched)
{
	FramePiece::HandleIsBeingTouchedChanged(oldIsTouched, newIsTouched);
	UpdateHighlighted();
}

void Face::UpdateModel()
{
	constexpr auto zeroLength = Length::from_value(0);
	const auto widghtAndHeight = GetWidthAndHeight();
	const auto thickness = max(2 * GetTheme()->GetFrameFaceInnerThickness(), 2 * GetTheme()->GetFrameFaceOuterThickness());

	switch (mMode)
	{
		case Mode::Invisible:
			SetSpecifiedVisible(false);
            //mPlane->SetIsDoubleSided(false);
			SetSize(X(widghtAndHeight), Y(widghtAndHeight), zeroLength);
			break;
		case Mode::Solid:
            //mPlane->SetIsDoubleSided(true);
            SetSize(X(widghtAndHeight), Y(widghtAndHeight), thickness);
			UpdatePartsPositions();
			mOuter->SetSpecifiedVisible(true);
			SetSpecifiedVisible(true);
            break;
		case Mode::Wisp:
            //mPlane->SetIsDoubleSided(false);
			SetSize(X(widghtAndHeight), Y(widghtAndHeight), thickness);
			UpdatePartsPositions();
			mOuter->SetSpecifiedVisible(false);
			SetSpecifiedVisible(true);
			break;
	}

	UpdateHighlighted();
}

void Face::UpdatePartsPositions()
{
	const auto zeroLength = Length::from_value(0);
	const auto innerThickness = GetTheme()->GetFrameFaceInnerThickness();
	const auto outerThickness = GetTheme()->GetFrameFaceInnerThickness();
	
	mInner->SetPosition(zeroLength, zeroLength, innerThickness/2);
	mOuter->SetPosition(zeroLength, zeroLength, -outerThickness/2);
}

void Face::UpdateHighlighted()
{
	if (mIsHighlightedSpecified or (mMode == Mode::Solid and GetIsBeingTouched()))
	{
		//mPlane->SetMaterial(Material::Highlighted);
		mInner->SetMaterial(Material::Highlighted);
		mOuter->SetMaterial(Material::Highlighted);
	}
	else if (mMode == Mode::Solid)
	{
		//mPlane->SetMaterial(Material::Regular);
		mInner->SetMaterial(Material::Regular);
		mOuter->SetMaterial(Material::Regular);
	}
	else
	{
		//mPlane->SetMaterial(Material::Translucent);
		mInner->SetMaterial(Material::Translucent);
	}
}
