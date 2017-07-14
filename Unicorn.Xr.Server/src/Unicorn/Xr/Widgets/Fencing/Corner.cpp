#include "Corner.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;

using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Fencing;

Corner::Corner() :
	GrabbableFencePiece("Fence Corner"),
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
				double width = theme->GetFenceCornerThickness();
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

void Corner::HandleTouchStarted(const shared_ptr<Touch> &touch)
{
	mHighlightedInternally = GetIsBeingTouched();
	mCube->SetHighlighted(mHighlightedExternally || mHighlightedInternally);
}

void Corner::HandleTouchEnded(const shared_ptr<Touch> &touch)
{
	mHighlightedInternally = GetIsBeingTouched();
	mCube->SetHighlighted(mHighlightedExternally || mHighlightedInternally);
}
