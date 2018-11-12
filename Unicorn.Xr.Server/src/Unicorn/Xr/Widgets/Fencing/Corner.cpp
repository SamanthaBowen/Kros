#include "Corner.hpp"

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets::Fencing;

Corner::Corner() :
	GrabbableFencePiece("Fence Corner"),
	mHighlightedExternally(false),
	mHighlightedInternally(false),
	mCube(AddChildUnowned(make_unique<Cube>(Material::Regular)))
{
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

void Corner::HandleThemeChanged()
{
	const auto theme = GetTheme();

	if (theme)
	{
		const auto width = theme->GetFenceCornerThickness();
		SetSize(width, width, width);
	}
}

void Corner::HandleSizeChanged(const Size &oldSize, const Size &newSize)
{
	mCube->SetSize(newSize);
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
