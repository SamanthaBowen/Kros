#include "Corner.hpp"

using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Fencing;

static const double cWidth = 0.04;

Corner::Corner()
{
	mCube = AddChild(yield_shared(new Cube()));
	AddSizeChangedHandler([this](auto &&, auto &&newSize) { mCube->SetSize(newSize); });

	SetSize({{cWidth, cWidth, cWidth}});
}
