#include "Face.hpp"

#include <boost/qvm/vec_access.hpp>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::detail::Framing;

Face::Face(Axis axis, bool position) :
	FramePiece("Frame Face"),
	mPosition({ axis, position }),
	mMode(Mode::Solid),
	mIsHighlightedSpecified(false),
	//mPlane(AddChildUnowned(make_unique<Plane>(false)))
	mInner(AddChildUnowned(make_unique<InsideOutCube>(false))),
	//mOuter(AddChildUnowned(make_unique<Cube>(false)))
	mOuter(AddChildUnowned(make_unique<Cube>(true)))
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
	UpdateMaterial();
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
	constexpr auto zeroLength = Length::from_value(0);
	const auto widghtAndHeight = GetWidthAndHeight();
	const auto thickness = max(2 * GetTheme()->GetFrameFaceInnerThickness(), 2 * GetTheme()->GetFrameFaceOuterThickness());

	switch (mMode)
	{
		case Mode::Invisible:
			SetSpecifiedIsPresented(false);
            //mPlane->SetIsDoubleSided(false);
			SetSize(X(widghtAndHeight), Y(widghtAndHeight), zeroLength);
			break;
		case Mode::Solid:
            //mPlane->SetIsDoubleSided(true);
            SetSize(X(widghtAndHeight), Y(widghtAndHeight), thickness);
			UpdateParts();
			//mInner->SetSpecifiedIsPresented(true);
			mInner->SetSpecifiedIsPresented(false);
			mOuter->SetSpecifiedIsPresented(true);
			SetSpecifiedIsPresented(true);
            break;
		case Mode::Wisp:
            //mPlane->SetIsDoubleSided(false);
			SetSize(X(widghtAndHeight), Y(widghtAndHeight), thickness);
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

void Face::UpdateMaterial()
{
	const auto &style = GetEffectiveStyle();

	// TODO: Use Pseudotags instead.

	if (mIsHighlightedSpecified or (mMode == Mode::Solid and GetIsBeingGrabbed()))
	{
		const auto material = GetTheme()->GetMaterial(Xr::detail::Material::Highlighted);

		//mPlane->SetMaterial(material);
		mInner->SetMaterial(material);
		mOuter->SetMaterial(material);
	}
	else if (mMode == Mode::Solid)
	{
		const auto material = style.Boxing.FrameMaterial;

		//mPlane->SetMaterial(material);
		mInner->SetMaterial(material);
		mOuter->SetMaterial(material);
	}
	else
	{
		const auto material = GetTheme()->GetMaterial(Xr::detail::Material::Translucent);

		//mPlane->SetMaterial(material);
		mInner->SetMaterial(material);
	}
}
