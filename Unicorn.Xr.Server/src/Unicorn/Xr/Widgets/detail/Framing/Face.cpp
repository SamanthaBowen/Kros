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
	mInner(AddChildUnowned(make_unique<InsideOutCube>(Material::Regular, false))),
	//mOuter(AddChildUnowned(make_unique<Cube>(Material::Regular, false)))
	mOuter(AddChildUnowned(make_unique<Cube>(Material::Regular, true)))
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
	const auto thickness = max(2 * GetTheme()->GetFrameFaceInnerThickness(), 2 * GetTheme()->GetFrameFaceOuterThickness());
	
	SetSize(X(widthAndHeight), Y(widthAndHeight), thickness);
	UpdateParts();
}

void Face::HandleThemeChanged()
{
	UpdateModel();
}

void Face::HandleIsBeingGrabbedChanged(bool oldIsGrabbed, bool newIsGrabbed)
{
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
			UpdateParts();
			//mInner->SetSpecifiedVisible(true);
			mInner->SetSpecifiedVisible(false);
			mOuter->SetSpecifiedVisible(true);
			SetSpecifiedVisible(true);
            break;
		case Mode::Wisp:
            //mPlane->SetIsDoubleSided(false);
			SetSize(X(widghtAndHeight), Y(widghtAndHeight), thickness);
			UpdateParts();
			//mInner->SetSpecifiedVisible(true);
			mInner->SetSpecifiedVisible(false);
			mOuter->SetSpecifiedVisible(false);
			SetSpecifiedVisible(true);
			break;
	}

	UpdateHighlighted();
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
			outerThickness = GetTheme()->GetFrameWispOuterThickness();
			break;
		case Mode::Solid:
			innerThickness = GetTheme()->GetFrameFaceInnerThickness();
			outerThickness = GetTheme()->GetFrameFaceOuterThickness();
			break;
	}
	
	const auto size = GetSize();
	
	mInner->SetSize(X(size), Y(size), innerThickness);
	mOuter->SetSize(X(size), Y(size), outerThickness);
	
	mInner->SetPosition(zeroLength, zeroLength, innerThickness/2);
	mOuter->SetPosition(zeroLength, zeroLength, -outerThickness/2);
	
	SetGestureBoundingBox
	(
		Pose(zeroLength, zeroLength, (innerThickness - outerThickness)/2),
		{ X(size), Y(size), innerThickness + outerThickness }
	);
}

void Face::UpdateHighlighted()
{
	if (mIsHighlightedSpecified or (mMode == Mode::Solid and GetIsBeingGrabbed()))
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
