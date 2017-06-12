#include <boost/qvm/vec_access.hpp>

#include "Face.hpp"

using namespace boost::qvm;

using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Fencing;

static constexpr double cThickness = 0.005/0.02;

Face::Face() :
	FencePiece("Fence Face")
{
	mPlane = AddChild(yield_shared(new Plane()));
	AddSizeChangedHandler([this](auto &&, auto &&newSize) { mPlane->SetSize(newSize); });

	AddThemeChangedHandler
	(
		[this]()
		{
			auto &&theme = GetTheme();

			if (theme)
			{
				double thickness = cThickness * theme->GetFenceThickness();
				SetSize({{X(GetSize()), Y(GetSize()), thickness}});
			}
		}
	);
}

bool Face::GetGestureTargetable() const
{
	return false;
}

vec<double, 2> Face::GetWidthAndHeight() const
{
	return XY(GetSize());
}

void Face::SetWidthAndHeight(const vec<double, 2> &widthAndHeight)
{
	SetSize({{X(widthAndHeight), Y(widthAndHeight), Z(GetSize())}});
}
