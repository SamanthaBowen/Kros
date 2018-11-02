#include "Face.hpp"

#include <boost/qvm/vec_access.hpp>

#include "Unicorn/Xr/detail/Theme.hpp"

using namespace std;
using namespace boost::qvm;

using namespace Unicorn::Xr::detail;
using namespace Unicorn::Xr::detail::Parts;
using namespace Unicorn::Xr::Geometry;
using namespace Unicorn::Xr::Widgets::Fencing;

Face::Face() :
	FencePiece("Fence Face")
{
	mPlane = AddChildUnowned(make_unique<Plane>(Material::Inert, false));
	AddSizeChangedHandler([this](auto &&, auto &&newSize) { mPlane->SetSize(XY(newSize)); });

	AddThemeChangedHandler
	(
		[this]()
		{
			auto &&theme = GetTheme();

			if (theme)
			{
				const auto thickness = theme->GetFenceFaceThickness();
				SetSize({X(GetSize()), Y(GetSize()), thickness});
			}
		}
	);
}

vec<Length, 2> Face::GetWidthAndHeight() const
{
	return XY(GetSize());
}

void Face::SetWidthAndHeight(const vec<Length, 2> &widthAndHeight)
{
	SetSize({X(widthAndHeight), Y(widthAndHeight), Z(GetSize())});
}
