#include <boost/qvm/vec_access.hpp>

#include "Edge.hpp"

using namespace Unicorn::Xr::Parts;
using namespace Unicorn::Xr::Widgets::Fencing;

static const double cThickness = 0.02;

Edge::Edge() :
	FencePiece("Fence Edge")
{
	mCube = AddChild(yield_shared(new Cube()));
	AddSizeChangedHandler([this](auto &&, auto &&newSize) { mCube->SetSize(newSize); });

	SetSize({{cThickness, cThickness, cThickness}});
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
