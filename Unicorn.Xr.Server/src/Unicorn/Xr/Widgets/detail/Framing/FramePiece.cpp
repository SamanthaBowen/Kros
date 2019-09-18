#include "FramePiece.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::detail::Framing;

FramePiece::FramePiece(utf8 name) :
	Widget(move(name))
{
}

bool FramePiece::GetTouchTargetable() const
{
	return GetMode() != Mode::Invisible;
}

bool FramePiece::GetGrabTargetable() const
{
	return GetMode() == Mode::Solid;
}

void FramePiece::HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched)
{
	SetIsDebugSizeBoxVisible(newIsTouched);
	
	return mIsTouchedChanged(oldIsTouched, newIsTouched);
}

void FramePiece::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	mGrabChanged(grab, true);
}

void FramePiece::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	mGrabChanged(grab, false);
}
