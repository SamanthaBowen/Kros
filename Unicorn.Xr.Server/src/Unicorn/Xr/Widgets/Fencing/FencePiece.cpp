#include "FencePiece.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Fencing;

FencePiece::FencePiece() :
	FencePiece("Fence Piece")
{
}

FencePiece::FencePiece(const utf8 &name) :
	Widget(name)
{
}

void FencePiece::HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched)
{
	return mIsTouchedChanged(oldIsTouched, newIsTouched);
}
