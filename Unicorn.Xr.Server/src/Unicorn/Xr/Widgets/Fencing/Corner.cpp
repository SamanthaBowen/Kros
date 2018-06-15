#include "Corner.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets::Fencing;

Corner::Corner() :
	GrabbableFencePiece("Fence Corner"),
	mHighlightedExternally(false),
	mHighlightedInternally(false)
{
	mCube = AddChild(yield_shared(new Cube(Material::Regular)));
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
	UpdateHighlighted();
}

void Corner::HandleTouchStarted(const shared_ptr<Touch> &touch)
{
	mHighlightedInternally = GetIsBeingTouched();
	UpdateHighlighted();
}

void Corner::HandleTouchEnded(const shared_ptr<Touch> &touch)
{
	mHighlightedInternally = GetIsBeingTouched();
	UpdateHighlighted();
}

void Corner::UpdateHighlighted()
{
	if (mHighlightedExternally || mHighlightedInternally)
		mCube->SetMaterial(Material::Highlighted);
	else
		mCube->SetMaterial(Material::Regular);
}
