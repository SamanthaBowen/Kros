#include <boost/qvm/vec_access.hpp>

#include "Face.hpp"

using namespace boost::qvm;

using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Fencing;

static const double cThickness = 0.01;

Face::Face() :
	FencePiece("Fence Face")
{
	mPlane = AddChild(yield_shared(new Plane()));
	AddSizeChangedHandler([this](auto &&, auto &&newSize) { mPlane->SetSize(newSize); });

	SetSize({{cThickness, cThickness, cThickness}});
}

vec<double, 2> Face::GetWidthAndHeight() const
{
	return XY(GetSize());
}

void Face::SetWidthAndHeight(const vec<double, 2> &widthAndHeight)
{
	SetSize({{X(widthAndHeight), Y(widthAndHeight), Z(GetSize())}});
}
