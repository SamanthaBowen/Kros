#include "Corner.hpp"

using namespace std;

using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Fencing;

static constexpr double cWidth = 0.02/0.02;

Corner::Corner()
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

void Corner::HandleTouchStarted()
{
	mCube->SetHighlighted(true);
}

void Corner::HandleTouchEnded()
{
	mCube->SetHighlighted(false);
}
