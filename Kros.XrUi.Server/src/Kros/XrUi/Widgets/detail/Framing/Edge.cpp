#include "Edge.hpp"

#include <boost/qvm/vec_access.hpp>
#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Styling;
using namespace Unicorn::Xr::Widgets::detail::Framing;

Edge::Edge(Axis axis, vec<bool, 2> position) :
	FramePiece("Frame Edge"),
	mPosition({ axis, position }),
	mMode(Mode::Solid),
	mIsHighlightedSpecified(false),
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

void Edge::SetIsHighlighted(bool isHighlighted)
{
	mIsHighlightedSpecified = isHighlighted;
	UpdateMaterial();
}

Length Edge::GetLength() const
{
	return X(GetSize());
}

void Edge::SetLength(Length length)
{
	const auto &size = GetSize();
	SetSize(length, Y(size), Z(size));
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
			SetSize(length, zeroLength, zeroLength);
			break;
		case Mode::Solid:
		{
			const auto outerThickness = GetTheme()->GetFrameCornerOuterThickness();
			const auto innerThickness = GetTheme()->GetFrameCornerInnerThickness();
			const auto thickness = max(2 * outerThickness, 2 * innerThickness);
			
			SetSize(length, thickness, thickness);
			UpdateParts();
			SetSpecifiedIsPresented(true);
		}
			break;
		case Mode::Wisp:
		{
			const auto outerThickness = GetTheme()->GetFrameWispOuterThickness();
			const auto innerThickness = GetTheme()->GetFrameWispInnerThickness();
			const auto thickness = max(2 * outerThickness, 2 * innerThickness);
			
			SetSize(length, thickness, thickness);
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
	
	// TODO: Use Pseudotags instead.
	
	if (mIsHighlightedSpecified or (mMode == Mode::Solid and GetIsBeingTouched()))
		mCube->SetMaterial(GetTheme()->GetMaterial(Xr::detail::Material::Highlighted));
	else
		mCube->SetMaterial(style.Boxing.FrameMaterial);
}
