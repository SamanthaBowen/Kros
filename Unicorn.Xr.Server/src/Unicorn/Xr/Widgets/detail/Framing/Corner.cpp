#include "Corner.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::detail::Framing;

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
			SetSize(zeroLength, zeroLength, zeroLength);
			break;
		case Mode::Solid:
		{
			const auto outerThickness = GetTheme()->GetFrameCornerOuterThickness();
			const auto innerThickness = GetTheme()->GetFrameCornerInnerThickness();
			const auto width = max(2 * outerThickness, 2 * innerThickness);
			
			SetSize(width, width, width);
			UpdateParts();
			SetSpecifiedIsPresented(true);
		}
			break;
		case Mode::Wisp:
		{
			const auto outerThickness = GetTheme()->GetFrameWispOuterThickness();
			const auto innerThickness = GetTheme()->GetFrameWispInnerThickness();
			const auto width = max(2 * outerThickness, 2 * innerThickness);
			
			SetSize(width, width, width);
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
		mCube->SetMaterial(GetTheme()->GetMaterial(Xr::detail::Material::Highlighted));
	else
		mCube->SetMaterial(style.Boxing.FrameMaterial);
}
