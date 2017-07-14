#include "GrabbableFencePiece.hpp"

using namespace std;

using namespace Unicorn::Utils::Text;

using namespace Unicorn::Xr::Gestures;
using namespace Unicorn::Xr::Widgets;
using namespace Unicorn::Xr::Widgets::Fencing;

GrabbableFencePiece::GrabbableFencePiece(const utf8 &name) :
	FencePiece(name)
{
}

bool GrabbableFencePiece::GetGrabTargetable() const
{
	return true;
}

void GrabbableFencePiece::HandleGrabStarted(const shared_ptr<Grab> &grab)
{
	mGrabChangedHandler(grab, true);
}

void GrabbableFencePiece::HandleGrabEnded(const shared_ptr<Grab> &grab)
{
	mGrabChangedHandler(grab, false);
}
