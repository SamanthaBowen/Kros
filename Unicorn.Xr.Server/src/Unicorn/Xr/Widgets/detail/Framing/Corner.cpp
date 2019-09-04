#include "Corner.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets::detail::Framing;

Corner::Corner(vec<bool, 3> position) :
	FramePiece("Frame Corner"),
	mPosition(position),
	mMode(Mode::Solid),
	mIsHighlightedSpecified(false),
	mCube(AddChildUnowned(make_unique<Cube>(Material::Regular)))
{
}

void Corner::SetMode(Mode mode)
{
	mMode = mode;
	UpdateModel();
}

void Corner::SetIsHighlighted(bool isHighlighted)
{
	mIsHighlightedSpecified = isHighlighted;
	UpdateHighlighted();
}

void Corner::HandleThemeChanged()
{
	UpdateModel();
}

void Corner::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	const auto totalThickness = GetTheme()->GetFrameCornerOuterThickness() + GetTheme()->GetFrameCornerInnerThickness();
	
	mCube->SetSize(totalThickness, totalThickness, totalThickness);
}

void Corner::HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched)
{
	FramePiece::HandleIsBeingTouchedChanged(oldIsTouched, newIsTouched);
	UpdateHighlighted();
}

void Corner::UpdateModel()
{
	constexpr auto zeroLength = Length::from_value(0);
	const auto outerThickness = GetTheme()->GetFrameCornerOuterThickness();
	const auto innerThickness = GetTheme()->GetFrameCornerInnerThickness();
	const auto width = max(2 * outerThickness, 2 * innerThickness);

	switch (mMode)
	{
		case Mode::Invisible:
			SetSpecifiedVisible(false);
			SetSize(zeroLength, zeroLength, zeroLength);
			break;
		case Mode::Solid:
		case Mode::Wisp:
			SetSize(width, width, width);
			UpdateCubePosition();
			SetSpecifiedVisible(true);
			break;
	}

	UpdateHighlighted();
}

void Corner::UpdateCubePosition()
{
	const auto offsetScalar = (GetTheme()->GetFrameCornerOuterThickness() - GetTheme()->GetFrameCornerInnerThickness())/2;
	
	vec<Length, 3> offset;
	
	X(offset) = X(mPosition) ? offsetScalar : -offsetScalar;
	Y(offset) = Y(mPosition) ? offsetScalar : -offsetScalar;
	Z(offset) = Z(mPosition) ? offsetScalar : -offsetScalar;
	
	mCube->SetPosition(offset);
}

void Corner::UpdateHighlighted()
{
	if (mIsHighlightedSpecified or (mMode == Mode::Solid and GetIsBeingTouched()))
		mCube->SetMaterial(Material::Highlighted);
	else
		mCube->SetMaterial(Material::Regular);
}
