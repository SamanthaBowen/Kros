#include "FencePiece.hpp"

using namespace std;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Fencing;

FencePiece::FencePiece() :
	FencePiece("Fence Piece")
{
}

FencePiece::FencePiece(const string &name) :
	Widget(name)
{
}
