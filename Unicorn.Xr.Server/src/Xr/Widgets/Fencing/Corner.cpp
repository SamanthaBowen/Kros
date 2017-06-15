#include "Corner.hpp"

using namespace std;

using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Fencing;

static constexpr double cWidth = 0.02/0.02;

Corner::Corner() :
	FencePiece("Fence Corner"),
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
				double width = cWidth * theme->GetFenceThickness();
				SetSize({{width, width, width}});
			}
		}
	);
}

bool Corner::GetTouchTargetable() const
{
	return true;
}

void Corner::SetHighlighted(bool highlighted)
{
	mHighlightedExternally = highlighted;
	mCube->SetHighlighted(mHighlightedExternally || mHighlightedInternally);
}

void Corner::HandleTouchStarted()
{
	mHighlightedInternally = true;
	mCube->SetHighlighted(mHighlightedExternally || mHighlightedInternally);
}

void Corner::HandleTouchEnded()
{
	mHighlightedInternally = false;
	mCube->SetHighlighted(mHighlightedExternally || mHighlightedInternally);
}
