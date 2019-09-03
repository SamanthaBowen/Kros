#include "Edge.hpp"

#include <boost/qvm/vec_access.hpp>
#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets::detail::Framing;

Edge::Edge(Axis axis, vec<bool, 2> position) :
	FramePiece("Frame Edge"),
	mPosition({ axis, position }),
	mMode(Mode::Solid),
	mIsHighlightedSpecified(false),
	mCube(AddChildUnowned(make_unique<Cube>(Material::Regular)))
{
}

void Edge::SetMode(Mode mode)
{
	mMode = mode;
	UpdateModel();
}

void Edge::SetIsHighlighted(bool isHighlighted)
{
	mIsHighlightedSpecified = isHighlighted;
	UpdateHighlighted();
}

Length Edge::GetLength() const
{
	return X(GetSize());
}

void Edge::SetLength(Length length)
{
	const auto &size = GetSize();
	SetSize(length, Y(size), Z(size));
}

void Edge::HandleThemeChanged()
{
	UpdateModel();
}

void Edge::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mCube->SetSize(newSize);
}

void Edge::HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched)
{
	FramePiece::HandleIsBeingTouchedChanged(oldIsTouched, newIsTouched);
	UpdateHighlighted();
}

void Edge::UpdateModel()
{
	constexpr auto zeroLength = Length::from_value(0);
	const auto length = GetLength();
	const auto thickness = GetTheme()->GetFenceEdgeThickness();

	switch (mMode)
	{
		case Mode::Invisible:
			SetSpecifiedVisible(false);
			SetSize(length, zeroLength, zeroLength);
			break;
		case Mode::Solid:
		case Mode::Wisp:
			SetSize(length, thickness, thickness);
			SetSpecifiedVisible(true);
			break;
	}

	UpdateHighlighted();
}

void Edge::UpdateHighlighted()
{
	if (mIsHighlightedSpecified or (mMode == Mode::Solid and GetIsBeingTouched()))
		mCube->SetMaterial(Material::Highlighted);
	else
		mCube->SetMaterial(Material::Regular);
}
