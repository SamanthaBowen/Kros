#include "FramePiece.hpp"

using namespace std;

using namespace Kros::Utils::Text;

using namespace Kros::XrUi::Gestures;
using namespace Kros::XrUi::Widgets;
using namespace Kros::XrUi::Widgets::detail::Framing;

FramePiece::FramePiece(utf8 name) :
	UiElement(move(name))
{
}

bool FramePiece::GetTouchTargetableImpl() const
{
	return GetMode() != Mode::Invisible;
}

bool FramePiece::GetGrabTargetableImpl() const
{
	return GetMode() == Mode::Solid;
}

void FramePiece::HandleIsBeingTouchedChanged(bool oldIsTouched, bool newIsTouched)
{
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
