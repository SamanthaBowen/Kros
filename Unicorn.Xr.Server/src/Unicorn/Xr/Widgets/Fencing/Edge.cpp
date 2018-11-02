#include "Edge.hpp"

#include <boost/qvm/vec_access.hpp>
#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets::Fencing;

Edge::Edge() :
	GrabbableFencePiece("Fence Edge"),
	mHighlightedExternally(false),
	mHighlightedInternally(false)
{
	mCube = AddChildUnowned(make_unique<Cube>(Material::Regular));
	AddSizeChangedHandler([this](auto &&, auto &&newSize) { mCube->SetSize(newSize); });

	AddThemeChangedHandler
	(
		[this]()
		{
			auto &&theme = GetTheme();

			if (theme)
			{
				const auto thickness = theme->GetFenceEdgeThickness();
				SetSize(GetLength(), thickness, thickness);
			}
		}
	);
}

Length Edge::GetLength() const
{
	return X(GetSize());
}

void Edge::SetLength(Length length)
{
	auto &&size = GetSize();

	SetSize(length, Y(size), Z(size));
}

bool Edge::GetTouchTargetable() const
{
	return true;
}

void Edge::SetHighlighted(bool highlighted)
{
	mHighlightedExternally = highlighted;
	UpdateHighlighted();
}

void Edge::HandleTouchStarted(const shared_ptr<Touch> &touch)
{
	mHighlightedInternally = GetIsBeingTouched();
	UpdateHighlighted();
}

void Edge::HandleTouchEnded(const shared_ptr<Touch> &touch)
{
	mHighlightedInternally = GetIsBeingTouched();
	UpdateHighlighted();
}

void Edge::UpdateHighlighted()
{
	if (mHighlightedExternally || mHighlightedInternally)
		mCube->SetMaterial(Material::Highlighted);
	else
		mCube->SetMaterial(Material::Regular);
}
