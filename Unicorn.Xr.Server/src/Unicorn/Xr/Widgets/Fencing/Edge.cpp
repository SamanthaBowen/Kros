#include "Edge.hpp"

#include <boost/qvm/vec_access.hpp>
#include "Unicorn/Xr/detail/Theme.hpp"

using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Fencing;

Edge::Edge() :
	GrabbableFencePiece("Fence Edge"),
	mHighlightedExternally(false),
	mHighlightedInternally(false)
{
	mCube = AddChild(yield_shared(new Cube()));
	AddSizeChangedHandler([this](auto &&, auto &&newSize) { mCube->SetSize(newSize); });

	AddThemeChangedHandler
	(
		[this]()
		{
			auto &&theme = GetTheme();

			if (theme)
			{
				double thickness = theme->GetFenceEdgeThickness();
				SetSize({{GetLength(), thickness, thickness}});
			}
		}
	);
}

double Edge::GetLength() const
{
	return X(GetSize());
}

void Edge::SetLength(double length)
{
	auto &&size = GetSize();

	SetSize({{length, Y(size), Z(size)}});
}

bool Edge::GetTouchTargetable() const
{
	return true;
}

void Edge::SetHighlighted(bool highlighted)
{
	mHighlightedExternally = highlighted;
	mCube->SetHighlighted(mHighlightedExternally || mHighlightedInternally);
}

void Edge::HandleTouchStarted()
{
	mHighlightedInternally = true;
	mCube->SetHighlighted(mHighlightedExternally || mHighlightedInternally);
}

void Edge::HandleTouchEnded()
{
	mHighlightedInternally = false;
	mCube->SetHighlighted(mHighlightedExternally || mHighlightedInternally);
}
