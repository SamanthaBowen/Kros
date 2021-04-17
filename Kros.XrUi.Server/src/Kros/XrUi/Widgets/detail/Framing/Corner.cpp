#include "Corner.hpp"

#include "Kros/XrUi/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Kros::XrUi::detail::Parts;
using namespace Kros::XrUi::Geometry;
using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Styling;
using namespace Kros::XrUi::Widgets::detail::Framing;

Corner::Corner(vec<bool, 3> position) :
	FramePiece("Frame Corner"),
	mPosition(position),
	mMode(Mode::Solid),
	mIsHighlightedSpecified(false),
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

void Corner::SetIsHighlighted(bool isHighlighted)
{
	mIsHighlightedSpecified = isHighlighted;
	UpdateMaterial();
}

void Corner::HandleEffectiveStyleChanged(const Style &oldStyle, const Style &newStyle)
{
	UpdateModel();
}

void Corner::HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched)
{
	FramePiece::HandleIsBeingTouchedChanged(oldIsTouched, newIsTouched);
	UpdateMaterial();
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
	
	X(offset) = X(mPosition) ? offsetScalar : -offsetScalar;
	Y(offset) = Y(mPosition) ? offsetScalar : -offsetScalar;
	Z(offset) = Z(mPosition) ? offsetScalar : -offsetScalar;
	
	mCube->SetPosition(offset);
}

void Corner::UpdateMaterial()
{
	const auto &style = GetEffectiveStyle();
	
	// TODO: Use Pseudotags instead.
	
	if (mIsHighlightedSpecified or (mMode == Mode::Solid and GetIsBeingTouched()))
		mCube->SetMaterial(GetTheme()->GetMaterial(XrUi::detail::Material::Highlighted));
	else
		mCube->SetMaterial(style.Boxing.FrameMaterial);
}
